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
from tf2_ros import StaticTransformBroadcaster
from go2_msgs.msg import LocStatus, TaskStatus
from go2_common.node import CMD_QOS, SENSOR_QOS
from go2_per.online_mapping import OnlineMapper
from go2_per.realtime_evidence import RealtimeEvidence
from go2_task.realtime import Realtime


class Fixture(Node):
    def __init__(self):
        super().__init__('offline_realtime_fixture')
        self.loc=self.create_publisher(LocStatus,'/loc_status',CMD_QOS)
        self.task=self.create_publisher(TaskStatus,'/task_status',CMD_QOS)
        self.hit=self.create_publisher(LaserScan,'/per_obstacle_scan',SENSOR_QOS)
        self.free=self.create_publisher(LaserScan,'/per_free_scan',SENSOR_QOS)
        self.command=self.create_publisher(String,'/realtime/cmd',CMD_QOS)
        self.heartbeat=self.create_publisher(String,'/realtime/heartbeat',CMD_QOS)
        self.tf=StaticTransformBroadcaster(self)
        transforms=[]
        for parent,child in [('map','odom'),('odom','base_footprint')]:
            t=TransformStamped();t.header.frame_id=parent;t.child_frame_id=child;t.transform.rotation.w=1.
            transforms.append(t)
        self.tf.sendTransform(transforms)
        self.latest={};self.map=None;self.nav=None;self.goals=[]
        qos=QoSProfile(depth=1,durability=DurabilityPolicy.TRANSIENT_LOCAL)
        self.create_subscription(String,'/realtime/status',lambda m:self.latest.update(json.loads(m.data)),CMD_QOS)
        self.create_subscription(OccupancyGrid,'/map',lambda m:setattr(self,'map',m),qos)
        self.create_subscription(OccupancyGrid,'/per_nav_map',lambda m:setattr(self,'nav',m),qos)
        self.create_subscription(PoseStamped,'/goal_pose',lambda m:self.goals.append(m),CMD_QOS)
        self.create_timer(.1,self.publish)

    def publish(self):
        self.loc.publish(LocStatus(state=LocStatus.OK))
        self.task.publish(TaskStatus(mode='idle'))
        stamp=self.get_clock().now().to_msg()
        for pub,ranges in [(self.hit,[3.]*720),(self.free,[0.]*720)]:
            s=LaserScan();s.header.frame_id='base_footprint';s.header.stamp=stamp
            s.angle_min=-math.pi;s.angle_increment=2*math.pi/720;s.range_min=.1;s.range_max=6.
            s.ranges=ranges;pub.publish(s)


from go2_web.web_server import WebNode, Handler
from http.server import ThreadingHTTPServer
from sensor_msgs.msg import PointCloud2
from sensor_msgs_py.point_cloud2 import create_cloud_xyz32
from std_msgs.msg import Header
import threading, urllib.request, urllib.error

class WebFixture(Fixture):
    def __init__(self):
        super().__init__()
        self.cloud_pub=self.create_publisher(PointCloud2,'/dev_lidar_cloud',SENSOR_QOS)
    def publish(self):
        super().publish()
        h=Header();h.frame_id='base_footprint';h.stamp=self.get_clock().now().to_msg()
        self.cloud_pub.publish(create_cloud_xyz32(h,[(3*math.cos(i*math.pi/90),3*math.sin(i*math.pi/90),.2) for i in range(180)]))

rclpy.init(args=['--ros-args','-p','mode:=realtime','-p','port:=18088'])
nodes=[];executor=MultiThreadedExecutor(num_threads=4)
try:
    mapper=OnlineMapper();evidence=RealtimeEvidence();coordinator=Realtime();fixture=WebFixture();web=WebNode()
    Handler.node=web;server=ThreadingHTTPServer(("127.0.0.1",18088),Handler)
    threading.Thread(target=server.serve_forever,daemon=True).start()
    nodes=[mapper,evidence,coordinator,fixture,web]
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
    fixture.heartbeat.publish(String(data='test-owner'))
    fixture.command.publish(String(data=json.dumps({'action':'point','x':1.,'y':0.,'client':'test-owner'})))
    until(lambda:fixture.latest.get('error')=='motion_not_enabled')
    assert not fixture.goals
    fixture.command.publish(String(data=json.dumps({'action':'save'})))
    until(lambda:bool(fixture.latest.get('saved')))
    saved=Path(fixture.latest['saved']);assert saved.is_file() and saved.with_name('map.pgm').is_file()
    until(lambda:web.realtime is not None and web.live_map is not None and len(web.cloud.pts)>0)
    state=json.load(urllib.request.urlopen('http://127.0.0.1:18088/api/state',timeout=3))
    assert state['realtime']['healthy'] and not state['enable_motion'] and state['cloud_n']>0
    assert isinstance(state['realtime']['epoch'],str) and int(state['realtime']['epoch'])>2**53
    body=json.dumps(dict(action='explore',epoch=state['realtime']['epoch'],client='offline-test')).encode()
    request=urllib.request.Request('http://127.0.0.1:18088/api/realtime',data=body,headers={'Content-Type':'application/json','X-Go2':'1','Origin':'http://127.0.0.1:18088'})
    try:urllib.request.urlopen(request,timeout=3);raise AssertionError('motion request unexpectedly accepted')
    except urllib.error.HTTPError as e:assert e.code==409
    print('PREVIEW_READY http://127.0.0.1:18088/ cloud='+str(state['cloud_n']),flush=True)
    end=time.monotonic()+40
    done=Path(__file__).parent/'preview.done'
    while time.monotonic()<end and not done.exists():executor.spin_once(timeout_sec=.05)
    print('PASS actual ROS map/evidence/status/cloud -> actual HTTP state + movement permission gate',flush=True)
finally:
    if "server" in globals():server.shutdown();server.server_close()
    executor.shutdown(timeout_sec=2)
    for node in nodes:node.destroy_node()
    rclpy.shutdown()
