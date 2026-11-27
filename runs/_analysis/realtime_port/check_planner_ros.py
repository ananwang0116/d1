"""Domain77 integration with synthetic scans/status/TF; never starts hardware or SLAM."""
import json
import math
import os
import time
from pathlib import Path

assert os.environ.get('ROS_DOMAIN_ID') == '77'
os.environ.pop('GO2_DDS_CONFIG', None)
os.environ.pop('CYCLONEDDS_URI', None)
os.environ['GO2_RUN_DIR'] = str(Path(__file__).parent/'core_fixture_run')
Path(os.environ['GO2_RUN_DIR']).mkdir(exist_ok=True)
os.environ['GO2_GEOMETRY_FILE'] = str(Path(__file__).resolve().parents[3]/'src/go2_bringup/config/geometry.yaml')

import rclpy
from rclpy.executors import MultiThreadedExecutor
from rclpy.node import Node
from rclpy.qos import QoSProfile, DurabilityPolicy
from geometry_msgs.msg import TransformStamped, PoseStamped
from nav_msgs.msg import OccupancyGrid
from sensor_msgs.msg import LaserScan
from std_msgs.msg import String
from tf2_ros import StaticTransformBroadcaster, TransformBroadcaster
from go2_msgs.msg import LocStatus, TaskStatus
from go2_common.node import CMD_QOS, SENSOR_QOS
from go2_per.online_mapping import OnlineMapper
from go2_per.realtime_evidence import RealtimeEvidence
from go2_task.realtime import Realtime


class Fixture(Node):
    def __init__(self):
        super().__init__('offline_realtime_fixture')
        self.loc=self.create_publisher(LocStatus,'/loc_status',CMD_QOS)
        self.dynamic=TransformBroadcaster(self)
        self.hit=self.create_publisher(LaserScan,'/per_obstacle_scan',SENSOR_QOS)
        self.free=self.create_publisher(LaserScan,'/per_free_scan',SENSOR_QOS)
        self.command=self.create_publisher(String,'/realtime/cmd',CMD_QOS)
        self.heartbeat=self.create_publisher(String,'/realtime/heartbeat',CMD_QOS)
        self.tf=StaticTransformBroadcaster(self)
        transforms=[]
        for parent,child in [('map','odom')]:
            t=TransformStamped();t.header.frame_id=parent;t.child_frame_id=child;t.transform.rotation.w=1.
            transforms.append(t)
        self.tf.sendTransform(transforms)
        self.latest={};self.map=None;self.nav=None;self.goals=[];self.nav_goals=[];self.commands=[]
        qos=QoSProfile(depth=1,durability=DurabilityPolicy.TRANSIENT_LOCAL)
        self.create_subscription(String,'/realtime/status',lambda m:self.latest.update(json.loads(m.data)),CMD_QOS)
        self.create_subscription(OccupancyGrid,'/map',lambda m:setattr(self,'map',m),qos)
        self.create_subscription(OccupancyGrid,'/per_nav_map',lambda m:setattr(self,'nav',m),qos)
        self.create_subscription(PoseStamped,'/goal_pose',lambda m:self.goals.append(m),CMD_QOS)
        self.create_subscription(NavGoal,'/mot_nav_goal',lambda m:self.nav_goals.append(m),CMD_QOS)
        self.create_subscription(Twist,'/mot_nav_cmd_vel',lambda m:self.commands.append(m),CMD_QOS)
        self.create_timer(.1,self.publish)

    def publish(self):
        self.loc.publish(LocStatus(state=LocStatus.OK))
        stamp=self.get_clock().now().to_msg()
        t=TransformStamped();t.header.frame_id='odom';t.child_frame_id='base_footprint';t.header.stamp=stamp;t.transform.rotation.w=1.
        self.dynamic.sendTransform(t)
        for pub,ranges in [(self.hit,[3.]*720),(self.free,[0.]*720)]:
            s=LaserScan();s.header.frame_id='base_footprint';s.header.stamp=stamp
            s.angle_min=-math.pi;s.angle_increment=2*math.pi/720;s.range_min=.1;s.range_max=6.
            s.ranges=ranges;pub.publish(s)


from go2_task.task_executor import TaskExecutor
from go2_msgs.msg import NavGoal
from geometry_msgs.msg import Twist
import subprocess, signal
os.environ['GO2_SPEEDS_FILE']=str(Path(__file__).resolve().parents[3]/'src/go2_bringup/config/speeds.yaml')
planner_log=open(Path(__file__).parent/'planner_fixture.log','w')
planner=subprocess.Popen([str(Path(__file__).parent/'install/go2_nav/lib/go2_nav/mot_nav')],stdout=planner_log,stderr=subprocess.STDOUT)
rclpy.init(args=['--ros-args','-p','enable_motion:=true','-p','require_alignment:=false'])
nodes=[];executor=MultiThreadedExecutor(num_threads=4)
try:
    mapper=OnlineMapper();evidence=RealtimeEvidence();coordinator=Realtime();fixture=Fixture();tasks=TaskExecutor()
    nodes=[mapper,evidence,coordinator,fixture,tasks]
    for node in nodes:executor.add_node(node)
    def until(predicate, seconds=12):
        end=time.monotonic()+seconds
        while time.monotonic()<end:
            executor.spin_once(timeout_sec=.05)
            if predicate():return
        raise AssertionError('deadline: '+repr(fixture.latest))
    until(lambda:fixture.latest.get('healthy') and fixture.latest.get('known_cells',0)>100)
    print('READY_OFFLINE',fixture.latest,flush=True)
    assert fixture.map and fixture.nav
    assert len(fixture.map.data)==len(fixture.nav.data)
    assert all(v==100 for raw,v in zip(fixture.map.data,fixture.nav.data) if raw<0)
    assert fixture.count_publishers('/map')==1 and fixture.count_publishers('/per_nav_map')==1
    epoch=fixture.latest['epoch']
    fixture.heartbeat.publish(String(data=json.dumps(dict(client='test-owner',epoch=epoch))))
    until(lambda:coordinator.lease.fresh('test-owner',time.monotonic()),3)
    fixture.command.publish(String(data=json.dumps(dict(action='point',x=1.,y=0.,client='test-owner',epoch=epoch))))
    until(lambda:bool(fixture.nav_goals) and any(m.linear.x>0 for m in fixture.commands),12)
    assert not fixture.nav_goals[-1].use_yaw, 'missing heading must not force a final turn'
    assert fixture.count_publishers('/mot_nav_goal')==1
    assert fixture.count_publishers('/mot_nav_cmd_vel')==1
    print('ORIGINAL_PLANNER_CHAIN_OK goals='+str(len(fixture.nav_goals)),flush=True)
    # An observer heartbeat cannot renew the active owner's lease.
    end=time.monotonic()+6
    while time.monotonic()<end and fixture.latest.get('reason')!='web_lease_expired':
        fixture.heartbeat.publish(String(data=json.dumps(dict(client='observer',epoch=epoch))))
        executor.spin_once(timeout_sec=.05)
    assert fixture.latest.get('reason')=='web_lease_expired',fixture.latest
    until(lambda:tasks.mode=='idle' and fixture.commands and fixture.commands[-1].linear.x==0,4)
    print('PASS original C++ check/planner + task executor dispatch; observer cannot renew owner; cancel returns zero',flush=True)

finally:
    planner.send_signal(signal.SIGINT)
    try:planner.wait(timeout=8)
    except subprocess.TimeoutExpired:planner.kill();planner.wait()
    planner_log.close()
    executor.shutdown(timeout_sec=2)
    for node in nodes:node.destroy_node()
    rclpy.shutdown()
