from pathlib import Path
from types import SimpleNamespace as NS
import sys
import pytest
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from convert import convert_imu, G

def msg():
    return NS(header=NS(frame_id='imu_link'), linear_acceleration=NS(x=0.,y=0.,z=-1.), angular_velocity=NS(x=1.,y=2.,z=3.), linear_acceleration_covariance=[0.1,0,0,0,0.2,0,0,0,0.3], angular_velocity_covariance=[1,0,0,0,2,0,0,0,3], orientation_covariance=[0.]*9)
def test_si_rotation_covariance_and_input():
    m=msg(); o=convert_imu(m)
    assert o.linear_acceleration.z == pytest.approx(G)
    assert (o.angular_velocity.x,o.angular_velocity.y,o.angular_velocity.z) == pytest.approx((-2.,-1.,-3.))
    assert o.linear_acceleration_covariance[0] == pytest.approx(.2*G*G)
    assert o.header.frame_id == 'v5_body_imu' and o.orientation_covariance[0] == -1.
    assert m.linear_acceleration.z == -1.
def test_unknown_covariance_and_bad_frame():
    m=msg(); m.linear_acceleration_covariance[0]=-1
    assert convert_imu(m).linear_acceleration_covariance[0] == -1
    m.header.frame_id='rslidar_head'
    with pytest.raises(ValueError): convert_imu(m)
