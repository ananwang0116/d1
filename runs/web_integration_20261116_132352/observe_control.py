import json, math, time
from pathlib import Path
import rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from geometry_msgs.msg import Twist
from nav_msgs.msg import Odometry
from go2_msgs.msg import DevState
rclpy.init();node=Node('wganavi_control_observer')
rows=[]
def cmd(topic,m): rows.append([time.monotonic(),topic,m.linear.x,m.linear.y,m.angular.z])
def state(m): rows.append([time.monotonic(),'state',m.fault,m.state_age_s,m.velocity_mps[0],m.velocity_mps[1],m.yaw_speed_radps])
def loc(m): rows.append([time.monotonic(),'odom',m.pose.pose.position.x,m.pose.pose.position.y])
subs=[node.create_subscription(Twist,t,lambda m,t=t:cmd(t,m),qos_profile_sensor_data) for t in ('/dev_teleop_cmd_vel','/mot_cmd_vel','/safe_cmd_vel')]
subs += [node.create_subscription(DevState,'/dev_state',state,qos_profile_sensor_data),node.create_subscription(Odometry,'/loc_odom',loc,qos_profile_sensor_data)]
try:
 end=time.monotonic()+30
 while time.monotonic()<end:rclpy.spin_once(node,timeout_sec=.1)
finally:
 node.destroy_node();rclpy.shutdown()
result={}
for topic in ('/dev_teleop_cmd_vel','/mot_cmd_vel','/safe_cmd_vel'):
 samples=[r for r in rows if r[1]==topic]
 result[topic]={'count':len(samples),'nonzero':sum(any(abs(v)>1e-4 for v in r[2:]) for r in samples),'max_abs':[max((abs(r[i]) for r in samples),default=0) for i in (2,3,4)]}
poses=[r for r in rows if r[1]=='odom'];states=[r for r in rows if r[1]=='state']
if poses:result['pose_delta_xy']=[poses[-1][i]-poses[0][i] for i in (2,3)]
result['state_count']=len(states);result['fault_samples']=sum(bool(r[2]) for r in states)
path=Path('/home/robot/wganavi/runs/20261116_135638_realtime/control_observation_'+str(time.time_ns())+'.json')
with path.open('x') as f:json.dump({'summary':result,'samples':rows},f,indent=2)
print(json.dumps(result));print('SAVED',path)
