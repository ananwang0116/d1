import sys
from pathlib import Path
import numpy as np
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from imu_calibration_math import estimate_relative_gyro_rotation, BODY_RAW_TO_FLU

def test_static_and_single_axis_motion_are_not_full_calibration():
    t=np.linspace(0,10,300); a=np.column_stack((np.sin(t), t*0, t*0))
    assert estimate_relative_gyro_rotation(a,a)['status']=='insufficient_3d_excitation'
    assert estimate_relative_gyro_rotation(a*0,a*0)['status']=='insufficient_3d_excitation'

def test_known_rotation_recovered_with_bias():
    rng=np.random.default_rng(43); l=rng.normal(size=(500,3))
    r=np.array([[0.,-1,0],[1,0,0],[0,0,1.]])
    body_raw=(l@r.T)@BODY_RAW_TO_FLU+np.array([0.1,0.2,0.3])
    out=estimate_relative_gyro_rotation(body_raw,l)
    assert out['status']=='candidate_only_unverified'
    assert np.allclose(out['rotation_lidar_imu_to_body_imu'],r,atol=1e-10)
    assert out['rms_residual']<1e-10
