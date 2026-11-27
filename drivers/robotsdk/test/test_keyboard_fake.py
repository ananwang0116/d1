import os,pty,select,signal,subprocess,time
from pathlib import Path
import pytest
ROOT=Path(__file__).resolve().parents[3]

def test_key_expiry_stop_and_release_with_fake_sdk(tmp_path):
    binary=tmp_path/'keyboard'; log=tmp_path/'calls'
    subprocess.run(['g++','-std=c++17','-pthread','-I',str(ROOT/'drivers/robotsdk/test/fake'),'-I',str(ROOT/'drivers/robotsdk/src'),str(ROOT/'drivers/robotsdk/src/sdk_keyboard.cpp'),'-o',str(binary)],check=True,timeout=20)
    master,slave=pty.openpty()
    env=dict(os.environ,WGANAVI_EXCLUSIVE_CHECKED='1',WGANAVI_FAKE_LOG=str(log))
    proc=subprocess.Popen([str(binary),'--supervised'],stdin=slave,stdout=slave,stderr=slave,env=env,start_new_session=True)
    os.close(slave)
    try:
        data=b''; deadline=time.monotonic()+6
        while 'space/x'.encode() not in data and time.monotonic()<deadline:
            r,_,_=select.select([master],[],[],.2)
            if r:data+=os.read(master,4096)
        assert b'space/x' in data
        os.write(master,b'w');time.sleep(.7)
        os.kill(proc.pid,signal.SIGINT)
        assert proc.wait(timeout=5)==0
        calls=log.read_text().splitlines()
        moves=[line.split() for line in calls if line.startswith('move ')]
        first=next(i for i,x in enumerate(moves) if float(x[2])>0)
        assert any(float(x[2])==0 for x in moves[first+1:])
        assert calls[-2:]==['release','disconnect']
    finally:
        if proc.poll() is None:proc.kill();proc.wait()
        os.close(master)

def test_app_owner_is_never_taken_or_commanded(tmp_path):
    binary=tmp_path/'keyboard'; log=tmp_path/'calls'
    subprocess.run(['g++','-std=c++17','-pthread','-I',str(ROOT/'drivers/robotsdk/test/fake'),'-I',str(ROOT/'drivers/robotsdk/src'),str(ROOT/'drivers/robotsdk/src/sdk_keyboard.cpp'),'-o',str(binary)],check=True,timeout=20)
    master,slave=pty.openpty()
    env=dict(os.environ,WGANAVI_EXCLUSIVE_CHECKED='1',WGANAVI_FAKE_LOG=str(log),FAKE_APP_OWNER='1')
    proc=subprocess.Popen([str(binary),'--supervised'],stdin=slave,stdout=slave,stderr=slave,env=env,start_new_session=True)
    os.close(slave)
    try:
        assert proc.wait(timeout=6)==1
        assert log.read_text().splitlines()==['connect','disconnect']
    finally:
        if proc.poll() is None:proc.kill();proc.wait()
        os.close(master)

@pytest.mark.parametrize('setting', ['FAKE_NO_TAKE_ACK','FAKE_REJECT_TAKE'])
def test_unconfirmed_takeover_never_moves(tmp_path,setting):
    binary=tmp_path/'keyboard'; log=tmp_path/'calls'
    subprocess.run(['g++','-std=c++17','-pthread','-I',str(ROOT/'drivers/robotsdk/test/fake'),'-I',str(ROOT/'drivers/robotsdk/src'),str(ROOT/'drivers/robotsdk/src/sdk_keyboard.cpp'),'-o',str(binary)],check=True,timeout=20)
    master,slave=pty.openpty()
    env=dict(os.environ,WGANAVI_EXCLUSIVE_CHECKED='1',WGANAVI_FAKE_LOG=str(log),**{setting:'1'})
    proc=subprocess.Popen([str(binary),'--supervised'],stdin=slave,stdout=slave,stderr=slave,env=env,start_new_session=True)
    os.close(slave)
    try:
        assert proc.wait(timeout=7)==1
        calls=log.read_text().splitlines()
        assert calls==['connect','take','disconnect']
    finally:
        if proc.poll() is None:proc.kill();proc.wait()
        os.close(master)

def test_cancel_during_connect_never_requests_control(tmp_path):
    binary=tmp_path/'keyboard'; log=tmp_path/'calls'
    subprocess.run(['g++','-std=c++17','-pthread','-I',str(ROOT/'drivers/robotsdk/test/fake'),'-I',str(ROOT/'drivers/robotsdk/src'),str(ROOT/'drivers/robotsdk/src/sdk_keyboard.cpp'),'-o',str(binary)],check=True,timeout=20)
    master,slave=pty.openpty()
    env=dict(os.environ,WGANAVI_EXCLUSIVE_CHECKED='1',WGANAVI_FAKE_LOG=str(log),FAKE_SLOW_CONNECT='1')
    proc=subprocess.Popen([str(binary),'--supervised'],stdin=slave,stdout=slave,stderr=slave,env=env,start_new_session=True)
    os.close(slave)
    try:
        deadline=time.monotonic()+3
        while not log.exists() and time.monotonic()<deadline:time.sleep(.01)
        assert log.exists()
        os.kill(proc.pid,signal.SIGINT)
        assert proc.wait(timeout=4)==1
        assert log.read_text().splitlines()==['connect','disconnect']
    finally:
        if proc.poll() is None:proc.kill();proc.wait()
        os.close(master)

def test_unconfirmed_release_is_failure(tmp_path):
    binary=tmp_path/'keyboard'; log=tmp_path/'calls'
    subprocess.run(['g++','-std=c++17','-pthread','-I',str(ROOT/'drivers/robotsdk/test/fake'),'-I',str(ROOT/'drivers/robotsdk/src'),str(ROOT/'drivers/robotsdk/src/sdk_keyboard.cpp'),'-o',str(binary)],check=True,timeout=20)
    master,slave=pty.openpty()
    env=dict(os.environ,WGANAVI_EXCLUSIVE_CHECKED='1',WGANAVI_FAKE_LOG=str(log),FAKE_NO_RELEASE_ACK='1')
    proc=subprocess.Popen([str(binary),'--supervised'],stdin=slave,stdout=slave,stderr=slave,env=env,start_new_session=True)
    os.close(slave)
    try:
        data=b'';deadline=time.monotonic()+6
        while b'space/x' not in data and time.monotonic()<deadline:
            r,_,_=select.select([master],[],[],.2)
            if r:data+=os.read(master,4096)
        assert b'space/x' in data
        os.kill(proc.pid,signal.SIGINT)
        assert proc.wait(timeout=7)==1
        assert log.read_text().splitlines()[-2:]==['release','disconnect']
    finally:
        if proc.poll() is None:proc.kill();proc.wait()
        os.close(master)

@pytest.mark.parametrize('trigger,expect_release', [('FAKE_FAULT',True),('FAKE_LOSS',False)])
def test_fault_or_control_loss_stops_worker(tmp_path,trigger,expect_release):
    binary=tmp_path/'keyboard'; log=tmp_path/'calls'
    subprocess.run(['g++','-std=c++17','-pthread','-I',str(ROOT/'drivers/robotsdk/test/fake'),'-I',str(ROOT/'drivers/robotsdk/src'),str(ROOT/'drivers/robotsdk/src/sdk_keyboard.cpp'),'-o',str(binary)],check=True,timeout=20)
    master,slave=pty.openpty()
    env=dict(os.environ,WGANAVI_EXCLUSIVE_CHECKED='1',WGANAVI_FAKE_LOG=str(log),**{trigger:'1'})
    proc=subprocess.Popen([str(binary),'--supervised'],stdin=slave,stdout=slave,stderr=slave,env=env,start_new_session=True)
    os.close(slave)
    try:
        data=b''; deadline=time.monotonic()+6
        while b'space/x' not in data and time.monotonic()<deadline:
            r,_,_=select.select([master],[],[],.2)
            if r:data+=os.read(master,4096)
        assert b'space/x' in data
        os.write(master,b'w')
        assert proc.wait(timeout=5)==1
        calls=log.read_text().splitlines()
        assert sum(line.startswith('move ') and float(line.split()[2])>0 for line in calls)==1
        assert ('release' in calls) == expect_release
        assert calls[-1]=='disconnect'
    finally:
        if proc.poll() is None:proc.kill();proc.wait()
        os.close(master)
