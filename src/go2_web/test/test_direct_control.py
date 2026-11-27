"""Run actual HTTP control methods with message doubles; no ROS/device actions."""
import ast
import json
import math
from pathlib import Path
import time
from types import SimpleNamespace as NS
from unittest.mock import Mock

import pytest

ROOT = Path(__file__).resolve().parents[1] / 'go2_web'


class Twist:
    def __init__(self):
        self.linear = NS(x=0., y=0., z=0.)
        self.angular = NS(x=0., y=0., z=0.)


def subject():
    rt = ast.parse((ROOT / 'realtime_web.py').read_text())
    # Import-free compilation executes the production class/functions. Only ROS
    # messages and publishers are doubles; cancellation/status order is tested.
    rt.body = [n for n in rt.body if not isinstance(n, (ast.Import, ast.ImportFrom))]
    scope = dict(json=json, math=math, time=time, re=__import__('re'), String=NS)
    exec(compile(rt, 'realtime_web.py', 'exec'), scope)
    server = ast.parse((ROOT / 'web_server.py').read_text())
    node = next(n for n in server.body if isinstance(n, ast.ClassDef) and n.name == 'WebNode')
    method = next(n for n in node.body if isinstance(n, ast.FunctionDef) and n.name == 'teleop')
    exec(compile(ast.Module(body=[method], type_ignores=[]), 'web_server.py', 'exec'), dict(scope, Twist=Twist), scope)
    n = scope['RealtimeWeb']()
    n.teleop = scope['teleop'].__get__(n)
    n.lock = __import__('threading').Lock()
    n.mode, n.session_id, n._accept_inputs = 'realtime', 'session', True
    n.run_args = {'enable_motion': 'true'}
    n.realtime = {'mode': 'point', 'epoch': '42'}
    n.realtime_stamp = time.monotonic()
    n.sync_stack = Mock()
    n.note = Mock()
    n.realtime_pub = Mock()
    n.realtime_map_pub = Mock()
    n.teleop_pub = Mock()
    n.task_active = Mock(return_value=True)
    n.manual_task_idle = lambda: not n.task_active()
    n.send_cmd = Mock()
    n.speeds = NS(back_mps=.1, forward_mps=.1, side_mps=.1, turn_radps=.2)
    return n


def test_held_key_survives_async_cancel_then_manual_feedback():
    n = subject()
    assert n.teleop(.1, 0, 0)['manual_pending']
    assert n.teleop_pub.publish.call_args.args[0].linear.x == 0
    assert json.loads(n.realtime_pub.publish.call_args.args[0].data) == {'action': 'manual'}
    # Repeat key messages hold zero, without repeatedly cancelling the task.
    assert n.teleop(.1, 0, 0)['manual_pending']
    assert n.realtime_pub.publish.call_count == 1
    n.realtime = {'mode': 'manual', 'epoch': '42'}
    n.realtime_stamp = time.monotonic()
    assert n.teleop(.1, 0, 0)['manual_pending']  # old task feedback still active
    n.task_active.return_value = False
    assert not n.teleop(.1, 0, 0)['manual_pending']
    assert n.teleop_pub.publish.call_args.args[0].linear.x == .1
    n.teleop(0, 0, 0)
    assert n.teleop_pub.publish.call_args.args[0].linear.x == 0
    assert n.realtime_pub.publish.call_count == 1  # keyup never resumes auto


def test_click_keyboard_cancels_before_any_nonzero_motion():
    n = subject()
    assert n.teleop(0, 0, 0, take_manual=True)['manual_pending']
    assert n.realtime_pub.publish.call_count == 1
    assert n.teleop_pub.publish.call_args.args[0].linear.x == 0


def test_new_auto_task_invalidates_manual_ack():
    n = subject()
    n.teleop(.1, 0, 0)
    n.realtime_stamp = time.monotonic()
    n.realtime['mode'] = 'manual'
    n.task_active.return_value = False
    assert not n.teleop(.1, 0, 0)['manual_pending']
    n.realtime_command({'action': 'point', 'x': 1, 'y': 2, 'epoch': '42', 'client': 'browser'})
    assert n.teleop(.1, 0, 0)['manual_pending']
    assert n.teleop_pub.publish.call_args.args[0].linear.x == 0
    assert json.loads(n.realtime_pub.publish.call_args.args[0].data)['action'] == 'manual'


def test_invalid_motion_and_readonly_do_not_publish():
    n = subject()
    with pytest.raises(ValueError): n.teleop(float('nan'), 0, 0)
    n.run_args['enable_motion'] = 'false'
    with pytest.raises(PermissionError): n.teleop(.1, 0, 0)
    n.teleop_pub.publish.assert_not_called()
    n.teleop(0, 0, 0)  # stop remains permitted


def test_missing_or_stale_task_feedback_cannot_acknowledge_takeover():
    import threading
    server = ast.parse((ROOT / 'web_server.py').read_text())
    node = next(n for n in server.body if isinstance(n, ast.ClassDef) and n.name == 'WebNode')
    method = next(n for n in node.body if isinstance(n, ast.FunctionDef) and n.name == 'manual_task_idle')
    scope = {'time': time}
    exec(compile(ast.Module(body=[method], type_ignores=[]), 'web_server.py', 'exec'), scope)
    n = NS(lock=threading.Lock(), latest={'task': None}, stamp={'task': time.time()})
    idle = scope['manual_task_idle'].__get__(n)
    assert not idle()
    n.latest['task'] = NS(mode='idle')
    assert idle()
    n.stamp['task'] = time.time() - 4
    assert not idle()
    n.stamp['task'] = time.time()
    n.latest['task'].mode = 'once'
    assert not idle()
