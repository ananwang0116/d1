"""Convert board central IMU to SI and board-configured FLU axes.

Board RTK site config uses Rz(-90deg) Rx(180deg), with 9.80665 m/s^2 per g.
The rotation is a site calibration to verify on this robot; position relative to
base and orientation quaternion are not known here.
"""
import copy
import math
G = 9.80665
# R = Rz(-90 deg) Rx(180 deg); signed permutation avoids floating rounding.
R = ((0., -1., 0.), (-1., 0., 0.), (0., 0., -1.))

def rotated(v, scale=1.):
    src=(v.x,v.y,v.z)
    return tuple(scale * sum(R[i][j]*src[j] for j in range(3)) for i in range(3))

def covariance(values, scale=1.):
    if values[0] == -1: return list(values)
    return [scale*scale*sum(R[i][k]*values[3*k+l]*R[j][l] for k in range(3) for l in range(3)) for i in range(3) for j in range(3)]

def convert_imu(msg):
    if msg.header.frame_id != 'imu_link': raise ValueError('unexpected central IMU frame')
    a, w = msg.linear_acceleration, msg.angular_velocity
    if not all(math.isfinite(x) for x in (a.x,a.y,a.z,w.x,w.y,w.z)): raise ValueError('nonfinite IMU sample')
    out = copy.deepcopy(msg)
    out.header.frame_id = 'v5_body_imu'
    out.linear_acceleration.x, out.linear_acceleration.y, out.linear_acceleration.z = rotated(a,G)
    out.angular_velocity.x, out.angular_velocity.y, out.angular_velocity.z = rotated(w)
    out.linear_acceleration_covariance = covariance(msg.linear_acceleration_covariance,G)
    out.angular_velocity_covariance = covariance(msg.angular_velocity_covariance)
    # Do not mislabel an orientation quaternion in the old sensor frame as FLU.
    out.orientation_covariance[0] = -1.0
    return out
