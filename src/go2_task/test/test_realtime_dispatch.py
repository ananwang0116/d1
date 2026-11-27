"""Check real ROS message defaults without constructing a node or executor."""
import math
from types import SimpleNamespace
from unittest.mock import Mock

import pytest
from rclpy.time import Time
from go2_task.realtime import Realtime


@pytest.mark.parametrize('yaw', [None, 0., 1.2])
def test_optional_heading_is_preserved_when_dispatching_to_original_executor(yaw):
    node=SimpleNamespace(mode='point',pending={'x':1.,'y':2.,'yaw':yaw},
                         get_clock=lambda:SimpleNamespace(now=lambda:Time(seconds=1)),
                         goal_pub=Mock(),event=Mock())
    Realtime.dispatch(node)
    msg=node.goal_pub.publish.call_args.args[0]
    assert msg.header.frame_id=='map' and msg.pose.position.x==1.
    q=msg.pose.orientation
    if yaw is None:
        assert q.x==q.y==q.z==q.w==0.
    else:
        assert q.z==pytest.approx(math.sin(yaw/2)) and q.w==pytest.approx(math.cos(yaw/2))
