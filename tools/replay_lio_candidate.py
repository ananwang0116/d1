#!/usr/bin/python3
"""Bounded ROS_DOMAIN_ID=77 offline rosbag replay; no robot control."""
import os,signal,subprocess,sys,time,tempfile,yaml,argparse
from pathlib import Path
import rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from nav_msgs.msg import Odometry
from sensor_msgs.msg import PointCloud2, Imu
root=Path(__file__).resolve().parent.parent
parser=argparse.ArgumentParser(description='Isolated, provisional calibration offline LIO replay')
parser.add_argument('--bag', required=True, help='existing bag directory inside wganavi/runs')
parser.add_argument('--candidate-only', action='store_true', help='acknowledge unverified candidate calibration')
args=parser.parse_args()
if not args.candidate_only: parser.error('requires --candidate-only; the sensor calibration is unverified')
bag=Path(args.bag).resolve()
if not bag.is_relative_to((root/'runs').resolve()) or not (bag/'metadata.yaml').is_file():
    parser.error('bag must be an existing bag under this project runs directory')
run=Path(tempfile.mkdtemp(prefix='offline_check_',dir=str(bag.parent)))
tag='offline_'+run.name.rsplit('_',1)[-1]
config=yaml.safe_load((root/'src/legkilo/config/wganavi_airy_candidate.yaml').read_text())
config.update(lidar_topic='/front_lidar',imu_topic='/dev_imu',sensor_type='LIO',redundancy=False,lidar_type=3,time_scale=1.,lidar_time_offset=0.,
              extrinsic_T=[.348,.003,-.095],extrinsic_R=[0,0,1,0,1,0,-1,0,0],filter_num=4,
              loop_closure_enable=False,temp_result_save_folder=tag,auto_save_root=str(run/'exports'))
(run/'config.yaml').write_text(yaml.safe_dump(config,sort_keys=False))
(run/'qos.yaml').write_text('/front_lidar:\n  history: keep_last\n  depth: 10\n  reliability: reliable\n  durability: volatile\n  avoid_ros_namespace_conventions: false\n/imu_driver/imu_central:\n  history: keep_last\n  depth: 10\n  reliability: reliable\n  durability: volatile\n  avoid_ros_namespace_conventions: false\n')
(run/'NOT_CALIBRATED.txt').write_text('OFFLINE REPLAY ONLY. extrinsic_T is a provisional IMU-to-IMU estimate, not lidar optical centre. Time alignment and map quality are unverified. Do not use for motion.\n')
env=os.environ.copy();env.update(ROS_DOMAIN_ID='77',RMW_IMPLEMENTATION='rmw_zenoh_cpp',ROS_LOCALHOST_ONLY='1',OPENBLAS_NUM_THREADS='1',ROS_LOG_DIR=str(run/'ros_logs'))
assert os.environ.get('ROS_DOMAIN_ID')=='77' and os.environ.get('RMW_IMPLEMENTATION')=='rmw_zenoh_cpp' and os.environ.get('ROS_LOCALHOST_ONLY')=='1'
ps=[]; streams=[]; node=None; out={'odom':[],'cloud':[], 'input_cloud':[], 'input_imu':[]}
def spawn(name,args):
 f=(run/(name+'.log')).open('w');streams.append(f)
 p=subprocess.Popen(args,env=env,start_new_session=True,stdout=f,stderr=subprocess.STDOUT);ps.append((name,p));print('START',name,p.pid,flush=True);return p
def stop(p,wait=8):
 if p.poll() is None:
  os.killpg(p.pid,signal.SIGINT)
  try:p.wait(timeout=wait)
  except subprocess.TimeoutExpired:
   os.killpg(p.pid,signal.SIGTERM)
   try:p.wait(timeout=5)
   except subprocess.TimeoutExpired:os.killpg(p.pid,signal.SIGKILL);p.wait(timeout=5)
try:
 rclpy.init(args=[]);node=Node('wganavi_offline_replay_watch')
 for name in ('/front_lidar','/imu_driver/imu_central','/dev_imu','/kilo_odom'):
  if node.get_publishers_info_by_topic(name):raise RuntimeError('domain77 already has publisher: '+name)
 def odom(m): out['odom'].append((time.monotonic(),m.header.stamp.sec+m.header.stamp.nanosec*1e-9,m.pose.pose.position.x,m.pose.pose.position.y,m.pose.pose.position.z))
 def cloud(m):out['cloud'].append((time.monotonic(),m.width*m.height))
 subs=[node.create_subscription(PointCloud2,'/front_lidar',lambda m:out['input_cloud'].append(time.monotonic()),qos_profile_sensor_data), node.create_subscription(Imu,'/dev_imu',lambda m:out['input_imu'].append(time.monotonic()),qos_profile_sensor_data), node.create_subscription(Odometry,'/kilo_odom',odom,qos_profile_sensor_data),node.create_subscription(PointCloud2,'/kilo_cloud_world',cloud,qos_profile_sensor_data)]
 imu=spawn('imu',[sys.executable,str(root/'drivers/body_imu/body_imu.py')])
 binary=next((p for p in (root/'install/legkilo/lib/legkilo/legkilo_node',root/'runs/build_20261116/install/legkilo/lib/legkilo/legkilo_node') if p.exists()),root/'install/legkilo/lib/legkilo/legkilo_node')
 slam=spawn('lio',[str(binary),'--config_file='+str(run/'config.yaml'),'--stderrthreshold=0'])
 print('RUN',run,flush=True)
 deadline=time.monotonic()+30
 while time.monotonic()<deadline:
  if slam.poll() is not None or imu.poll() is not None:raise RuntimeError('adapter or LIO exited during startup')
  rclpy.spin_once(node,timeout_sec=.1)
  if node.get_subscriptions_info_by_topic('/front_lidar') and node.get_publishers_info_by_topic('/dev_imu'):
   break
 else:raise RuntimeError('input subscriptions not ready')
 player=spawn('play',['ros2','bag','play',str(bag),'--rate','1.0'])
 deadline=time.monotonic()+50
 while time.monotonic()<deadline and player.poll() is None:
  if slam.poll() is not None or imu.poll() is not None:raise RuntimeError('LIO or IMU exited during playback')
  rclpy.spin_once(node,timeout_sec=.1)
 if player.poll() is None:raise RuntimeError('playback deadline exceeded')
 if player.returncode!=0:raise RuntimeError('playback failed '+str(player.returncode))
 end=time.monotonic()+5
 while time.monotonic()<end:
  if slam.poll() is not None:raise RuntimeError('LIO exited during drain')
  rclpy.spin_once(node,timeout_sec=.1)
 print('INPUT_COUNTS',len(out['input_cloud']),len(out['input_imu']),flush=True)
 print('OUTPUT', 'odom',len(out['odom']),'cloud',len(out['cloud']),'first_cloud_points',out['cloud'][0][1] if out['cloud'] else 0,flush=True)
 if out['odom']:
  p0=out['odom'][0];p1=out['odom'][-1];print('ODOM_DELTA_XYZ',[round(p1[i]-p0[i],4) for i in (2,3,4)],flush=True)
 if len(out['odom'])<3 or not out['cloud']:raise RuntimeError('LIO output incomplete')
 print('OFFLINE_INPUT_REPLAY_PASS_NOT_A_MAPPING_VALIDATION',flush=True)
finally:
 for name,p in reversed(ps):stop(p,50 if name=='lio' else 5);print('STOPPED',name,p.pid,p.returncode,flush=True)
 if node:node.destroy_node()
 if rclpy.ok():rclpy.shutdown()
 for f in streams:f.close()
