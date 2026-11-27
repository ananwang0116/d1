import struct
import sys
from pathlib import Path
from types import SimpleNamespace as NS
import numpy as np
import pytest
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from transform import transform_cloud

def message(big=False):
    endian = '>' if big else '<'
    data = bytearray(40)
    struct.pack_into(endian+'ffff', data, 0, 0.5, 2., 3., 42.)
    struct.pack_into(endian+'ffff', data, 20, 0.2, -2., 4., 43.)
    fields = [NS(name=n, offset=i*4, datatype=7, count=1) for i,n in enumerate(('x','y','z','intensity'))]
    return NS(header=NS(frame_id='rslidar_head'), fields=fields, point_step=16, row_step=20,
              width=1, height=2, is_bigendian=big, data=data)

@pytest.mark.parametrize('big', [False, True])
def test_axes_height_and_preserve_other_fields_and_padding(big):
    m = message(big); out = transform_cloud(m); endian = '>' if big else '<'
    assert out.header.frame_id == 'v5_front_ground'
    assert struct.unpack_from(endian+'ffff',out.data,0) == pytest.approx((3.,2.,0.,42.))
    assert struct.unpack_from(endian+'ffff',out.data,20) == pytest.approx((4.,-2.,0.3,43.))
    assert bytes(out.data[16:20]) == bytes(m.data[16:20])
    assert struct.unpack_from(endian+'f',m.data,0)[0] == 0.5

def test_wrong_frame_rejected():
    m=message(); m.header.frame_id='rslidar_tail'
    with pytest.raises(ValueError): transform_cloud(m)
