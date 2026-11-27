"""Front Airy point-cloud axis conversion; not an IMU or SLAM calibration."""
import copy
import array
import numpy as np


def transform_cloud(msg):
    if msg.header.frame_id != 'rslidar_head':
        raise ValueError('expected front lidar frame rslidar_head')
    fields = {f.name: f for f in msg.fields}
    if any(k not in fields or fields[k].datatype != 7 or fields[k].count != 1 for k in ('x', 'y', 'z')):
        raise ValueError('expected float32 x/y/z fields')
    if any(fields[k].offset < 0 or fields[k].offset + 4 > msg.point_step for k in ('x', 'y', 'z')):
        raise ValueError('invalid field offset')
    if msg.row_step < msg.width * msg.point_step or len(msg.data) != msg.row_step * msg.height:
        raise ValueError('invalid cloud layout')
    offsets = [fields[k].offset for k in ('x', 'y', 'z')]
    if len(set(offsets)) != 3 or any(abs(a-b) < 4 for i,a in enumerate(offsets) for b in offsets[i+1:]):
        raise ValueError('overlapping coordinates')
    endian = '>f4' if msg.is_bigendian else '<f4'
    data = bytearray(msg.data)
    def view(field):
        return np.ndarray((msg.height, msg.width), dtype=endian, buffer=data,
                          offset=fields[field].offset, strides=(msg.row_step, msg.point_step))
    x, y, z = (view(k) for k in ('x', 'y', 'z'))
    old_x, old_z = x.copy(), z.copy()
    x[:] = old_z             # front = raw z
    z[:] = -old_x + 0.5     # up = -raw x; origin directly below lidar on assumed ground
    out = copy.copy(msg)
    out.header = copy.deepcopy(msg.header)
    out.header.frame_id = 'v5_front_ground'
    # array('B') lets rclpy retain packed bytes instead of validating each byte.
    out.data = array.array('B', data)
    return out
