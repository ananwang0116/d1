#!/usr/bin/env python3
"""Offline, provisional rigid-body IMU lever-arm fit; never writes robot configuration.

Input capture from imu_lidar_probe.py. Results are only candidates: the method
assumes two rigidly attached IMUs, SI gyros, g accelerometers, common sampling
clock after a proposed time shift, and sufficient angular acceleration.
"""
import argparse,json
import numpy as np
from scipy.signal import savgol_filter
from imu_calibration_math import BODY_RAW_TO_FLU, estimate_relative_gyro_rotation

def skew(v):
    x,y,z=v
    return np.array([[0,-z,y],[z,0,-x],[-y,x,0]])

def estimate(body,lidar,shift_s=-0.015):
    t=body[:,0]+shift_s
    idx=np.searchsorted(lidar[:,0],t).clip(1,len(lidar)-1)
    prev=idx-1
    idx=np.where(abs(lidar[prev,0]-t)<abs(lidar[idx,0]-t),prev,idx)
    mask=(abs(lidar[idx,0]-t)<.01)
    body=body[mask]; lidar=lidar[idx[mask]]
    if len(body)<500:return {'status':'insufficient_matches'}
    # Resample to uniform 200Hz; timestamps, not callback arrival times.
    keep=np.r_[True,np.diff(body[:,0])>0]
    body=body[keep];lidar=lidar[keep]
    t=np.arange(body[0,0],body[-1,0],.005)
    if len(t)<500:return {'status':'insufficient_duration'}
    def resample(a):return np.column_stack([np.interp(t,body[:,0],a[:,i]) for i in range(3)])
    bg=resample(body[:,1:4]); lg=resample(lidar[:,1:4])
    split=len(t)//2
    align=estimate_relative_gyro_rotation(bg[:split],lg[:split],min_axis_std=.01)
    if 'rotation_lidar_imu_to_body_imu' not in align:
        return {'status':'rotation_unobservable','alignment':align}
    rot=np.asarray(align['rotation_lidar_imu_to_body_imu'])
    omega=bg@BODY_RAW_TO_FLU.T
    # Remove gyro bias using the median of the lowest-variance 0.5s window.
    means=np.array([omega[i:i+100].mean(axis=0) for i in range(0,len(omega)-100,100)])
    stds=np.array([np.linalg.norm(omega[i:i+100].std(axis=0)) for i in range(0,len(omega)-100,100)])
    bias=means[np.argmin(stds)]; omega=omega-bias
    window=41
    w=savgol_filter(omega,window,3,axis=0)
    alpha=savgol_filter(omega,window,3,deriv=1,delta=.005,axis=0)
    bacc=savgol_filter(resample(body[:,4:7])@BODY_RAW_TO_FLU.T*9.80665,window,3,axis=0)
    lacc=savgol_filter(resample(lidar[:,4:7])@rot.T*9.80665,window,3,axis=0)
    delta=lacc-bacc
    design=np.asarray([skew(a)+skew(wi)@skew(wi) for a,wi in zip(alpha,w)])
    eye=np.broadcast_to(np.eye(3),(len(t),3,3))
    A=np.concatenate((design,eye),axis=2)
    # Separate fit and test in time. Drop filter edges and overlap around split.
    pad=window
    Atrain=A[pad:split-pad].reshape(-1,6); ytrain=delta[pad:split-pad].reshape(-1)
    coef,_,rank,svals=np.linalg.lstsq(Atrain,ytrain,rcond=None)
    test=A[split+pad:-pad]; ytest=delta[split+pad:-pad]
    err=np.einsum('nij,j->ni',test,coef)-ytest
    base=ytest-coef[3:]
    return {'status':'candidate_only_unverified', 'definition':'front lidar IMU relative to body IMU, expressed in body FLU',
      'assumed_time_shift_s':shift_s,'rotation_candidate':rot.tolist(),
      'lever_arm_m':coef[:3].tolist(), 'constant_accel_difference_mps2':coef[3:].tolist(),
      'design_rank':int(rank),'design_singular_values':svals.tolist(),
      'heldout_rms_mps2':float(np.sqrt(np.mean(np.sum(err**2,axis=1)))),
      'heldout_baseline_rms_mps2':float(np.sqrt(np.mean(np.sum(base**2,axis=1)))),
      'bias_window_gyro_std':float(np.min(stds)), 'samples':len(t),
      'warning':'not optical-center translation; unknown sensor filtering, calibration, slip and time offset; requires independent validation'}

def main():
    parser=argparse.ArgumentParser();parser.add_argument('capture');parser.add_argument('--shift',type=float,default=-.015);args=parser.parse_args()
    with np.load(args.capture,allow_pickle=False) as d:out=estimate(d['body'],d['lidar'],args.shift)
    print(json.dumps(out,indent=2,ensure_ascii=False))
if __name__=='__main__':main()
