"""Run built ROS bridge against fake implementation of real vendor headers.
Set WGANAVI_TEST_BRIDGE to the isolated dev_bridge binary. No robot I/O.
"""
import os
from pathlib import Path
import signal
import subprocess
import threading
import time
import pytest
import rclpy
from geometry_msgs.msg import Twist

BINARY=os.environ.get('WGANAVI_TEST_BRIDGE','/tmp/wganavi_sdk_offline/build/dev_bridge')

class Session:
    def __init__(self,tmp_path,extra=None,probe=0,prepare=False):
        self.log=tmp_path/'sdk_calls';self.out=tmp_path/'stdout';self.heartbeat=tmp_path/'heartbeat'
        self.alive=True;self.expired=False
        def heartbeat():
            while self.alive:
                target=self.heartbeat.with_suffix('.next')
                target.write_text(str(0 if self.expired else time.monotonic()))
                target.chmod(0o600);target.replace(self.heartbeat);time.sleep(.05)
        self.thread=threading.Thread(target=heartbeat);self.thread.start()
        while not self.heartbeat.exists():time.sleep(.01)
        env=dict(os.environ,WGANAVI_EXCLUSIVE_CHECKED='1',WGANAVI_SUPERVISOR_PID=str(os.getpid()),WGANAVI_SUPERVISOR_HEARTBEAT=str(self.heartbeat),FAKE_SDK_LOG=str(self.log),**(extra or {}))
        self.stream=self.out.open('w')
        self.process=subprocess.Popen([BINARY,'--ros-args','-p','enable_hardware:=true','-p','enable_motion:=true','-p',f'stationary_probe_s:={float(probe)}','-p',f'prepare_general_mode:={str(prepare).lower()}'],stdout=self.stream,stderr=self.stream,env=env)
    def ready(self):
        deadline=time.monotonic()+6
        while time.monotonic()<deadline:
            if 'READY:' in self.out.read_text():return
            if self.process.poll() is not None:break
            time.sleep(.02)
        raise AssertionError(self.out.read_text())
    def calls(self):return self.log.read_text().splitlines() if self.log.exists() else []
    def close(self):
        if self.process.poll() is None:self.process.send_signal(signal.SIGINT)
        try:self.process.wait(timeout=7)
        finally:
            if self.process.poll() is None:self.process.kill();self.process.wait()
            self.alive=False;self.thread.join();self.stream.close()

@pytest.fixture(scope='module')
def publisher():
    rclpy.init();node=rclpy.create_node('offline_bridge_command_test');pub=node.create_publisher(Twist,'/safe_cmd_vel',10)
    yield pub
    node.destroy_node();rclpy.shutdown()

def send(pub,seconds=.5):
    msg=Twist();msg.linear.x=.1;msg.linear.y=.05;msg.angular.z=.15
    end=time.monotonic()+seconds
    while time.monotonic()<end:pub.publish(msg);time.sleep(.03)

def test_default_disabled_without_sdk_connection(tmp_path):
    p=subprocess.Popen([BINARY],env=dict(os.environ,FAKE_SDK_LOG=str(tmp_path/'log')),stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    try:
        time.sleep(.5);assert p.poll() is None and not (tmp_path/'log').exists()
        p.send_signal(signal.SIGINT);assert p.wait(timeout=5)==0
        assert b'no SDK client created' in p.stdout.read()
    finally:
        if p.poll() is None:p.kill();p.wait()

def test_stationary_probe_never_subscribes_to_motion(tmp_path,publisher):
    s=Session(tmp_path,probe=.6)
    try:
        s.ready();send(publisher,.4)
        assert s.process.wait(timeout=6)==0
        moves=[line for line in s.calls() if line.startswith('move ')]
        assert moves and all(line=='move 0.000000 0.000000 0.000000' for line in moves)
        assert 'RELEASE_SUCCESS' in s.out.read_text()
    finally:s.close()

def test_velocity_units_and_lease_stop(tmp_path,publisher):
    s=Session(tmp_path)
    try:
        s.ready();send(publisher,.8);time.sleep(.5)
        moves=[line for line in s.calls() if line.startswith('move ')]
        assert 'move 0.100000 0.100000 0.100000' in moves
        assert moves[-1]=='move 0.000000 0.000000 0.000000'
        s.process.send_signal(signal.SIGINT);assert s.process.wait(timeout=6)==0
        assert s.calls()[-2:]==['release','disconnect']
    finally:s.close()

@pytest.mark.parametrize('setting',['FAKE_APP','FAKE_NO_ACK','FAKE_NO_SPEED_ACK'])
def test_app_and_missing_ack_never_move(tmp_path,setting):
    s=Session(tmp_path,{setting:'1'})
    try:
        assert s.process.wait(timeout=7)==1
        assert not any(line.startswith('move ') and line!='move 0.000000 0.000000 0.000000' for line in s.calls())
        if setting=='FAKE_APP':assert s.calls()==['connect','disconnect']
        elif setting=='FAKE_NO_ACK':assert s.calls()==['connect','take','disconnect']
        else:assert 'speed 1' in s.calls() and 'LOW speed ACK' in s.out.read_text()
    finally:s.close()

@pytest.mark.parametrize('setting',['FAKE_FAULT','FAKE_LOST'])
def test_fault_and_loss_exit_without_further_motion(tmp_path,publisher,setting):
    s=Session(tmp_path,{setting:'1'})
    try:
        s.ready();send(publisher,.8);assert s.process.wait(timeout=7)==1
        moves=[line for line in s.calls() if line.startswith('move ') and line!='move 0.000000 0.000000 0.000000']
        assert len(moves)==1
        assert ('release' in s.calls())==(setting=='FAKE_FAULT')
    finally:s.close()

def test_supervisor_expiry_stops_and_releases(tmp_path,publisher):
    s=Session(tmp_path)
    try:
        s.ready();send(publisher,.5);s.expired=True
        assert s.process.wait(timeout=7)==1
        assert s.calls()[-3:]==['move 0.000000 0.000000 0.000000','release','disconnect']
    finally:s.close()

def test_release_state_required_beyond_ack(tmp_path):
    s=Session(tmp_path,{'FAKE_STICKY_OWNER':'1'},probe=.1)
    try:
        assert s.process.wait(timeout=7)==1
        assert 'Release ACK/state not confirmed' in s.out.read_text()
    finally:s.close()


def test_one_hz_sdk_state_is_not_fabricated_as_fresh(tmp_path,publisher):
    from go2_msgs.msg import DevState
    node=rclpy.create_node('offline_bridge_state_observer');samples=[]
    sub=node.create_subscription(DevState,'/dev_state',lambda msg:samples.append(msg),10)
    s=Session(tmp_path,{'FAKE_ONE_HZ':'1'})
    try:
        s.ready();deadline=time.monotonic()+1.8
        while time.monotonic()<deadline:rclpy.spin_once(node,timeout_sec=.05)
        healthy=[m for m in samples if not m.fault]
        assert len(healthy)>10
        assert any(m.state_age_s>.5 for m in healthy)
        assert any(m.state_age_s<.2 for m in healthy)
        assert all(m.gait_type==255 and __import__('math').isnan(m.body_height_m) and __import__('math').isnan(m.position_m[0]) for m in healthy)
    finally:s.close();node.destroy_node()


def test_motion_requires_supervisor_before_sdk_creation(tmp_path):
    env={k:v for k,v in os.environ.items() if not k.startswith('WGANAVI_')}
    env['FAKE_SDK_LOG']=str(tmp_path/'log')
    p=subprocess.run([BINARY,'--ros-args','-p','enable_hardware:=true','-p','enable_motion:=true'],env=env,capture_output=True,timeout=5)
    assert p.returncode==1 and not (tmp_path/'log').exists()
    assert b'live exclusive supervisor required' in p.stderr


def test_explicit_general_preparation_requires_ack_and_state(tmp_path):
    s=Session(tmp_path,{'FAKE_STAIR':'1'},probe=.1,prepare=True)
    try:
        assert s.process.wait(timeout=7)==0
        assert 'mode 1' in s.calls() and 'speed 1' in s.calls()
        assert s.calls().index('mode 1')<s.calls().index('speed 1')
        assert all(line=='move 0.000000 0.000000 0.000000' for line in s.calls() if line.startswith('move '))
    finally:s.close()

def test_general_preparation_is_never_implicit(tmp_path):
    s=Session(tmp_path,{'FAKE_STAIR':'1'},probe=.1)
    try:
        assert s.process.wait(timeout=7)==1
        assert not any(line.startswith('mode ') for line in s.calls())
        assert 'speed 1' not in s.calls()
    finally:s.close()

def test_general_mode_missing_ack_prevents_low_setup_and_motion(tmp_path):
    s=Session(tmp_path,{'FAKE_STAIR':'1','FAKE_NO_MODE_ACK':'1'},probe=.1,prepare=True)
    try:
        assert s.process.wait(timeout=7)==1
        assert 'mode 1' in s.calls() and 'speed 1' not in s.calls()
        assert 'GENERAL mode ACK and post-request state not confirmed' in s.out.read_text()
    finally:s.close()
