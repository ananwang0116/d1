#!/usr/bin/env python3
"""Read-only IMU timing and observability probe; never estimates translation from rest."""
import json
import argparse
from pathlib import Path
import time
import numpy as np
import rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import Imu
from imu_calibration_math import estimate_relative_gyro_rotation

class Probe(Node):
    def __init__(self):
        super().__init__('wganavi_imu_lidar_probe')
        self.data = {'body': [], 'lidar': []}
        self.subs = [self.create_subscription(Imu, '/imu_driver/imu_central', lambda m: self.add('body',m), qos_profile_sensor_data),
                     self.create_subscription(Imu, '/front_lidar/imu', lambda m: self.add('lidar',m), qos_profile_sensor_data)]
    def add(self, key, m):
        if len(self.data[key]) >= 30000: return
        self.data[key].append((m.header.stamp.sec+m.header.stamp.nanosec*1e-9,
            m.angular_velocity.x,m.angular_velocity.y,m.angular_velocity.z,
            m.linear_acceleration.x,m.linear_acceleration.y,m.linear_acceleration.z))

def report(data):
    out = {'source_topics': ['/imu_driver/imu_central','/front_lidar/imu'],
           'translation_observable_from_rest': False, 'orientation_calibrated': False}
    for key,rows in data.items():
        a = np.asarray(rows, dtype=float)
        if len(a)<20:
            out[key] = {'samples':len(a), 'status':'insufficient'}
            continue
        dt = np.diff(a[:,0]); valid=dt[dt>0]
        out[key] = {'samples':len(a), 'stamp_hz_median':float(1/np.median(valid)) if len(valid) else None,
                    'nonmonotonic_stamps':int(np.sum(dt<=0)),
                    'mean_acceleration':np.mean(a[:,4:7],axis=0).round(5).tolist(),
                    'gyro_dynamic_rms':float(np.sqrt(np.mean(np.sum((a[:,1:4]-np.mean(a[:,1:4],axis=0))**2,axis=1))))}
    if any(out.get(k,{}).get('samples',0)<20 for k in ('body','lidar')):
        out['status']='insufficient_samples';return out
    b=np.asarray(data['body'],dtype=float); l=np.asarray(data['lidar'],dtype=float)
    times=b[:,0]; order=np.argsort(l[:,0]); l=l[order]
    nearest=np.searchsorted(l[:,0],times).clip(1,len(l)-1)
    left=nearest-1; choose=np.where(np.abs(l[left,0]-times)<np.abs(l[nearest,0]-times),left,nearest)
    matched=np.abs(l[choose,0]-times)<0.015
    out['matched_samples_within_15ms']=int(np.count_nonzero(matched))
    if np.any(matched):out['nearest_stamp_delta_median_ms']=float(np.median((l[choose[matched],0]-times[matched])*1000))
    out['gyro_alignment'] = estimate_relative_gyro_rotation(b[matched,1:4], l[choose[matched],1:4])
    out['status'] = out['gyro_alignment']['status']
    return out

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--seconds', type=float, default=12.)
    parser.add_argument('--save', help='unique .npz path under the project runs directory')
    args=parser.parse_args()
    if not 5 <= args.seconds <= 120: parser.error('seconds must be between 5 and 120')
    destination = None
    if args.save:
        destination = Path(args.save).resolve()
        allowed = (Path(__file__).resolve().parents[1] / 'runs').resolve()
        if not destination.is_relative_to(allowed) or destination.suffix != '.npz':
            parser.error('save path must be a .npz inside project runs')
        destination.parent.mkdir(parents=True, exist_ok=True)
        if destination.exists(): parser.error('refusing to overwrite existing capture')
    rclpy.init(); n=Probe(); start=time.monotonic()
    try:
        while time.monotonic()-start<args.seconds:
            rclpy.spin_once(n,timeout_sec=0.1)
        if destination:
            with destination.open('xb') as f:
                np.savez_compressed(f, body=np.asarray(n.data['body']), lidar=np.asarray(n.data['lidar']))
        out=report(n.data)
        if destination:out['capture_path']=str(destination)
        print(json.dumps(out,ensure_ascii=False,indent=2),flush=True)
    finally:
        n.destroy_node()
        if rclpy.ok():rclpy.shutdown()
if __name__=='__main__':main()
