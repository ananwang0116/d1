from pathlib import Path
import sys
import numpy as np
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from estimate_imu_lever_arm import estimate, skew
from imu_calibration_math import BODY_RAW_TO_FLU

def test_short_record_rejected():
    assert estimate(np.zeros((3,7)),np.zeros((3,7)))['status']=='insufficient_matches'

def test_dynamic_rigid_body_lever_arm():
    t=np.arange(0,20,.005); w=np.column_stack((.3*np.sin(1.1*t),.25*np.sin(1.7*t),.2*np.sin(2.3*t)))
    w[t<1]=0
    alpha=np.gradient(w,.005,axis=0)
    r=np.array([.34,-.04,.18]); mat=np.asarray([skew(a)+skew(x)@skew(x) for a,x in zip(alpha,w)])
    accel=np.tile([0.,0.,9.80665],(len(t),1)); sensor_acc=accel+np.einsum('nij,j->ni',mat,r)
    body=np.column_stack((1000+t,w@BODY_RAW_TO_FLU,accel@BODY_RAW_TO_FLU/9.80665))
    lidar=np.column_stack((1000+t-.015,w,sensor_acc/9.80665))
    out=estimate(body,lidar)
    assert out['status']=='candidate_only_unverified'
    assert np.allclose(out['lever_arm_m'],r,atol=.05)
    assert out['heldout_rms_mps2'] < .02
