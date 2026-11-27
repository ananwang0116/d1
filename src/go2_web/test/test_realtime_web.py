"""Offline API/ownership checks: no ROS node, network, robot or real launch."""
import collections
import json
import threading
import time
from types import SimpleNamespace as NS
from unittest.mock import Mock

import numpy as np
import pytest
from std_msgs.msg import String

from go2_web import web_logic as wl
from go2_web.realtime_web import RealtimeWeb, validate_command
from go2_web.stack_manager import StackManager
from go2_web.web_server import Handler, WebNode


@pytest.mark.parametrize('action', ['point', 'explore', 'resume'])
def test_motion_actions_refused_before_publication_without_explicit_permission(action):
    n = bridge(motion=False)
    with pytest.raises(PermissionError):
        n.realtime_command(dict(action=action, client='browser', epoch='1794560000000000001', x=1., y=2.))
    n.realtime_pub.publish.assert_not_called()


def bridge(motion=True):
    class Bridge(RealtimeWeb):
        pass
    n = Bridge()
    n.mode, n.session_id, n._accept_inputs = 'realtime', 'session', True
    n.lock = threading.Lock()
    n.run_args = {'enable_motion': 'true' if motion else 'false'}
    n.sync_stack = Mock()
    n.realtime_pub = Mock()
    n.realtime_map_pub = Mock()
    n.realtime_heartbeat_pub = Mock()
    n.note = Mock()
    n.realtime = None
    n.live_map, n.live_map_image, n.evidence, n.evidence_image = None, b'', None, b''
    n.nav_path, n.route_preview, n.cloud, n.cloud_q = [], [], wl.CloudAccumulator(), collections.deque()
    return n


def test_protocol_lease_save_and_readonly_controls():
    n = bridge(motion=False)
    for action in ('pause', 'stop', 'manual'):
        n.realtime_command(dict(action=action))
    n.realtime_command(dict(action='save'))
    assert n.realtime_map_pub.publish.call_args.args[0].data == 'save'
    n.realtime_heartbeat('browser', '1794560000000000001')
    assert json.loads(n.realtime_heartbeat_pub.publish.call_args.args[0].data) == {'client': 'browser', 'epoch': '1794560000000000001'}
    with pytest.raises(ValueError):
        n.realtime_heartbeat('', '1794560000000000001')
    n._accept_inputs = False
    with pytest.raises(PermissionError):
        n.realtime_heartbeat('browser', '1794560000000000001')


def test_point_validation_and_stopping_session():
    n = bridge()
    for body in ({'action':'point', 'x':float('nan'), 'y':1, 'client':'c'},
                 {'action':'point', 'x':1, 'y':2}, {'action':'point', 'client':'c'}):
        with pytest.raises(ValueError):
            n.realtime_command(body)
    n.realtime_command(dict(action='point', epoch='1794560000000000001', x=1, y=2, yaw=None, client='c', arbitrary='ignored'))
    assert json.loads(n.realtime_pub.publish.call_args.args[0].data) == dict(action='point', epoch='1794560000000000001', x=1, y=2, yaw=None, client='c')
    n._accept_inputs = False
    with pytest.raises(PermissionError):
        n.realtime_command(dict(action='explore', epoch='1794560000000000001', client='c'))


def test_status_and_online_image_cannot_repopulate_stopped_session():
    n = bridge()
    n.realtime = None
    n.live_map_rev, n.live_map_image, n.live_map = 0, b'', None
    n.on_realtime(String(data='[]'))
    assert n.realtime is None
    n.on_realtime(String(data='{"epoch":"42","healthy":true,"mode":"manual"}'))
    assert n.realtime['healthy']
    msg = NS(header=NS(frame_id='map'), info=NS(width=2, height=2, resolution=.1, map_load_time=NS(sec=0,nanosec=42),
        origin=NS(position=NS(x=0., y=0.), orientation=NS(x=0.,y=0.,z=0.,w=1.))), data=[-1, 0, 100, 0])
    n.on_live_map(msg)
    assert n.live_map_rev == 1 and n.live_map_image.startswith(b'\x89PNG')
    n._accept_inputs = False
    n.on_realtime(String(data='{"mode":"point"}'))
    n.on_live_map(msg)
    assert n.realtime['mode'] == 'manual' and n.live_map_rev == 1


def test_realtime_launch_needs_no_saved_map_and_uses_real_launch(tmp_path, monkeypatch):
    launched = []
    class Proc:
        pid = 43210
        returncode = None
        def poll(self):
            return self.returncode
    def popen(cmd, **kwargs):
        launched.append(cmd)
        return Proc()
    monkeypatch.setattr('go2_web.stack_manager.subprocess.Popen', popen)
    manager = StackManager(tmp_path)
    manager.start('realtime', '', False)
    assert launched[0][:4] == ['ros2', 'launch', 'go2_bringup', 'go2.launch.py']
    assert 'mode:=realtime' in launched[0] and 'enable_motion:=false' in launched[0]
    assert not any(arg.startswith(('map:=', 'use_sim_time:=')) for arg in launched[0])
    first = manager.status()['session_id']
    manager.proc.returncode = 0
    manager.start('realtime', '', False)
    assert manager.status()['session_id'] != first
    with pytest.raises(ValueError):
        StackManager(tmp_path, launch_cmd=['ros2','launch','go2_bringup','go2.launch.py','slam:=liosam']).start('realtime', '', False)
    with pytest.raises(ValueError):
        StackManager(tmp_path).start('nav', 'missing', False)
    with pytest.raises(ValueError):
        StackManager(tmp_path).start('realtime', '', 'false')


def test_same_mode_restart_clears_all_server_display_caches(tmp_path):
    n = object.__new__(WebNode)
    n.managed = True
    n.lock = threading.Lock()
    n.mode, n.session_id, n.nav_cloud_ttl_s = 'realtime', 'old', 5.
    n._accept_inputs, n._pending_tf_reset = True, False
    n.cloud, n.cloud_q = wl.CloudAccumulator(), collections.deque([(None, None, None, None)])
    n.cloud.add(np.array([[1., 2., 3.]], np.float32))
    n.cloud_frame, n.map_odom_seen = 'map', (1,2,3)
    n.track, n.marks, n.health, n.nav_path, n.markers, n.route_preview = [1], [2], [3], [4], [5], [6]
    n.aligned, n.last_align, n.pose, n.evidence_ttl, n._preview_future = True, {}, (9,9,0,'map'), {}, object()
    n.latest, n.stamp, n.events = {'loc':object(), 'scan':[1]}, {'loc':1., 'scan':1.}, collections.deque(['old'])
    n.realtime, n.live_map, n.evidence = {}, {}, {}
    n.evidence_image, n.live_map_image, n.realtime_stamp = b'old', b'old', 100.
    n.run, n.last_stack_state, n.note = None, 'starting', Mock()
    n.stack = NS(status=lambda:dict(state='starting', mode='realtime', map='', session_id='new', pid=1, since=1., enable_motion=False), run_dir=lambda:None)
    n._sync_stack_locked()
    assert n.session_id == 'new' and n._pending_tf_reset and not n._accept_inputs
    assert n.pose is None and n.live_map is None and n.evidence is None and n.realtime is None
    assert not len(n.cloud.pts) and not n.cloud_q and not n.track and not n.route_preview
    assert type(n.cloud) is wl.EvidenceCloudAccumulator
    n.cloud.add(np.array([[1., 2., 0.5]], np.float32), now=0.0)
    assert n.cloud.expire(now=4.0) == 0 and len(n.cloud.pts) == 1
    assert n.cloud.expire(now=5.5) == 1 and len(n.cloud.pts) == 0
    assert all(v is None for v in n.latest.values()) and not n.events


def test_http_goal_and_task_routes_cannot_bypass_realtime_command_gate():
    n = bridge(motion=False)
    for path, body in [('/api/realtime',dict(action='explore', epoch='1794560000000000001', client='c')),
                       ('/api/goal', dict(x=1, y=2, epoch='1794560000000000001', client='c')),
                       ('/api/task', dict(command='run_once'))]:
        h = NS(path=path, headers={'X-Go2':'1'}, node=n, same_origin=lambda:True,
               body=lambda:body, json=Mock(), fail=Mock())
        Handler.do_POST(h)
        assert h.fail.call_args.args[0] == 409
        n.realtime_pub.publish.assert_not_called()


@pytest.mark.parametrize('epoch', [None, 0, -1, True, 42, 1.5, '', '0', '-1', '01', '1.5'])
def test_motion_and_heartbeat_reject_missing_or_invalid_epoch(epoch):
    n = bridge()
    with pytest.raises(ValueError):
        n.realtime_command(dict(action='explore', client='c', epoch=epoch))
    with pytest.raises(ValueError):
        n.realtime_heartbeat('c', epoch)
    n.realtime_pub.publish.assert_not_called()
    n.realtime_heartbeat_pub.publish.assert_not_called()


def test_realtime_keeps_real_cloud_transform_and_trace_pipeline():
    """A real-format lidar packet still produces a transformed live 3D cloud."""
    import struct
    from geometry_msgs.msg import TransformStamped
    from rclpy.serialization import serialize_message
    from sensor_msgs.msg import PointCloud2, PointField
    n = object.__new__(WebNode)
    n.lock, n.session_id, n._accept_inputs = threading.Lock(), 'cloud-session', True
    n.mode, n.cloud_n = 'realtime', 4
    n.cloud, n.cloud_q = wl.RecentCloudAccumulator(ttl_s=5.), collections.deque()
    n.cloud_frame, n.map_odom_seen = '', None
    n.latest, n.stamp = {'loc': NS(state=0)}, {'loc':time.time()}
    n.trace_cloud, n.note = Mock(), Mock()
    transform = TransformStamped()
    transform.header.frame_id, transform.child_frame_id = 'map', 'mid360_link'
    transform.header.stamp.sec = 123
    transform.transform.translation.x = 2.
    transform.transform.rotation.w = 1.
    n.tf_buffer = NS(lookup_transform=lambda *_:transform)
    packet = PointCloud2()
    packet.header.frame_id, packet.header.stamp.sec = 'mid360_link', 123
    packet.width, packet.height, packet.point_step, packet.row_step = 1, 1, 12, 12
    packet.fields = [PointField(name=name, offset=offset, datatype=PointField.FLOAT32, count=1)
                     for name, offset in [('x',0),('y',4),('z',8)]]
    packet.data = struct.pack('<fff', 1., 2., .5)
    n.on_cloud(serialize_message(packet))
    n.drain_clouds()
    assert n.cloud_frame == 'map'
    assert np.allclose(n.cloud.pts, [[3.,2.,.5]])
    assert n.trace_cloud.call_args.args[3] == 'accepted'
    assert not n.cloud_q


def test_old_or_invalid_status_never_reverts_current_epoch_or_clears_cloud():
    n = bridge()
    n.on_realtime(String(data='{"epoch":"1794560000000000002","mode":"manual"}'))
    n.cloud.add(np.array([[1., 2., 3.]], np.float32))
    for epoch in ('1794560000000000001', '0', '', 42, None):
        n.on_realtime(String(data=json.dumps(dict(epoch=epoch, mode='point'))))
    assert n.realtime['epoch'] == '1794560000000000002'
    assert n.realtime['mode'] == 'manual' and len(n.cloud.pts) == 1


@pytest.mark.parametrize('field,value', [('resolution',0.), ('resolution',float('nan')),
    ('x',float('inf')), ('w',0.), ('z',.5)])
def test_bad_live_grid_geometry_is_not_rendered(field, value):
    n = bridge()
    n.live_map_rev = 0
    msg = NS(header=NS(frame_id='map'), info=NS(width=2,height=2,resolution=.1,
        map_load_time=NS(sec=0,nanosec=42),
        origin=NS(position=NS(x=0.,y=0.),orientation=NS(x=0.,y=0.,z=0.,w=1.))),data=[0]*4)
    if field == 'resolution':msg.info.resolution = value
    elif field == 'x':msg.info.origin.position.x = value
    else:setattr(msg.info.origin.orientation,field,value)
    n.on_live_map(msg)
    assert n.live_map is None and n.live_map_rev == 0
