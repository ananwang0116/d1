"""Realtime console bridge; task/perception nodes remain the control authorities.

The HTTP layer validates scope and explicit motion permission before publishing.
No robot lifecycle or alternate planner lives here.
"""
import json
import math
import re
import time

import numpy as np
from std_msgs.msg import String

MOTION_ACTIONS = frozenset(('point', 'explore', 'resume'))
ACTIONS = MOTION_ACTIONS | {'manual', 'pause', 'stop', 'save'}


def valid_epoch(epoch):
    # Nanosecond epochs exceed JavaScript's exact integer range: keep them opaque.
    return isinstance(epoch, str) and re.fullmatch(r'[1-9][0-9]*', epoch) is not None


def validate_command(body, *, mode, enable_motion):
    if mode != 'realtime':
        raise ValueError('先启动实时导航')
    if not isinstance(body, dict) or body.get('action') not in ACTIONS:
        raise ValueError('invalid realtime action')
    action = body['action']
    if action in MOTION_ACTIONS:
        epoch = body.get('epoch')
        if not valid_epoch(epoch):
            raise ValueError('current positive decimal string map epoch required')
        if not enable_motion:
            raise PermissionError('未允许 ROS 运动：请停止后勾选运动许可再启动')
        if not isinstance(body.get('client'), str) or not 0 < len(body['client']) <= 80:
            raise ValueError('explicit control client required; reload the page')
    if action == 'point':
        try:
            finite = all(math.isfinite(float(body[k])) for k in ('x', 'y'))
            finite = finite and (body.get('yaw') is None or math.isfinite(float(body['yaw'])))
        except (KeyError, TypeError, ValueError):
            finite = False
        if not finite:
            raise ValueError('finite target required')
    # Forward only the supported protocol, never arbitrary HTTP fields.
    out = {'action': action}
    for key in ('client', 'epoch', 'x', 'y', 'yaw'):
        if key in body:
            out[key] = body[key]
    return out


class RealtimeWeb:
    def on_live_map(self, msg):
        session = self.session_id
        if not self._accept_inputs or self.mode != 'realtime' or msg.header.frame_id != 'map':
            return
        import cv2
        i = msg.info
        epoch = str(i.map_load_time.sec * 1_000_000_000 + i.map_load_time.nanosec)
        if not valid_epoch(epoch):
            return
        origin = i.origin
        q = origin.orientation
        values = (i.resolution, origin.position.x, origin.position.y, q.x, q.y, q.z, q.w)
        if not all(math.isfinite(v) for v in values) or i.resolution <= 0:
            return
        # The canvas renders an axis-aligned grid; do not mislabel a rotated grid.
        if max(abs(q.x), abs(q.y), abs(q.z)) > 1e-6 or abs(abs(q.w)-1.) > 1e-6:
            return
        current_epoch = (self.realtime or {}).get('epoch')
        if current_epoch is not None and epoch != current_epoch:
            return
        if i.width <= 0 or i.height <= 0 or i.width * i.height != len(msg.data):
            return
        grid = np.asarray(msg.data, np.int8).reshape(i.height, i.width)
        pixels = np.flipud(np.where(grid < 0, 205, np.where(grid >= 65, 30, 250)).astype(np.uint8))
        ok, image = cv2.imencode('.png', pixels)
        if not ok:
            return
        with self.lock:
            if session != self.session_id or not self._accept_inputs:
                return
            if (self.realtime or {}).get('epoch') not in (None, epoch):
                return
            self.live_map_rev += 1
            self.live_map_image = image.tobytes()
            self.live_map = dict(rev=self.live_map_rev, epoch=epoch, width=i.width, height=i.height, resolution=i.resolution,
                                 origin=[i.origin.position.x, i.origin.position.y])

    def on_realtime(self, msg):
        session = self.session_id
        if not self._accept_inputs or self.mode != 'realtime':
            return
        try:
            data = json.loads(msg.data)
        except (TypeError, ValueError):
            return
        if not isinstance(data, dict) or not valid_epoch(data.get('epoch')):
            return
        with self.lock:
            if session != self.session_id or not self._accept_inputs:
                return
            previous_epoch = (self.realtime or {}).get('epoch')
            if valid_epoch(previous_epoch) and int(data['epoch']) < int(previous_epoch):
                return
            if data.get('epoch') != previous_epoch:
                if self.live_map is not None and self.live_map.get('epoch') != data.get('epoch'):
                    self.live_map, self.live_map_image = None, b''
                self.evidence, self.evidence_image = None, b''
                self.nav_path, self.route_preview = [], []
                self.cloud.clear()
                self.cloud_q.clear()
            self.realtime, self.realtime_stamp = data, time.monotonic()

    def realtime_command(self, body):
        self.sync_stack()
        command = validate_command(body, mode=self.mode,
                                   enable_motion=str(self.run_args.get('enable_motion', '')).lower() == 'true')
        # Stopping, or a pending session reset, cannot accept new motion work.
        if command['action'] in MOTION_ACTIONS and not self._accept_inputs:
            raise PermissionError('实时会话尚未就绪或正在停止')
        if command['action'] in MOTION_ACTIONS:
            self._manual_takeover = None
        publisher = self.realtime_map_pub if command['action'] == 'save' else self.realtime_pub
        publisher.publish(String(data='save' if command['action'] == 'save' else json.dumps(command)))
        self.note('WEB_REALTIME', action=command['action'])

    def request_manual_takeover(self):
        """Ask the existing coordinator to cancel once, then await its feedback.

        The HTTP worker never waits on the ROS executor. Held keys retry teleop;
        until a newer manual status and idle task arrive we publish zero only.
        """
        now = time.monotonic()
        with self.lock:
            rt = dict(self.realtime) if self.realtime else None
            status_at = self.realtime_stamp
        if not self._accept_inputs or not rt or now - status_at >= 3.:
            raise PermissionError('等待实时状态更新后再操作键盘')
        key = (self.session_id, rt.get('epoch'))
        pending = getattr(self, '_manual_takeover', None)
        if pending is None or pending['key'] != key:
            pending = {'key': key, 'at': now}
            self._manual_takeover = pending
            # Coordinator.stop is the single existing owner that cancels tasks,
            # planning futures and automatic goals; no second velocity path.
            self.realtime_command({'action': 'manual'})
        acknowledged = (rt.get('mode') == 'manual' and status_at > pending['at']
                        and self.manual_task_idle())
        if not acknowledged and now - pending['at'] > 5.:
            raise PermissionError('手动接管未收到取消确认；保持停止，请检查实时任务状态')
        return acknowledged

    def realtime_heartbeat(self, client, epoch):
        self.sync_stack()
        if self.mode != 'realtime' or not self._accept_inputs:
            raise PermissionError('实时会话尚未就绪或正在停止')
        if not isinstance(client, str) or not 0 < len(client) <= 80:
            raise ValueError('invalid client lease')
        if not valid_epoch(epoch):
            raise ValueError('current positive decimal string map epoch required')
        self.realtime_heartbeat_pub.publish(String(data=json.dumps(dict(client=client, epoch=epoch))))
