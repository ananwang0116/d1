import json
import os
import time

import pytest

from go2_web.stack_manager import StackManager, check_supervisor


def environment(tmp_path):
    heart = tmp_path / 'heartbeat'
    heart.write_text(str(time.monotonic()))
    heart.chmod(0o600)
    manifest = tmp_path / 'stack_groups.jsonl'
    manifest.touch(mode=0o600)
    return dict(os.environ, WGANAVI_EXCLUSIVE_CHECKED='1', WGANAVI_SUPERVISOR_PID=str(os.getpid()),
                WGANAVI_SUPERVISOR_HEARTBEAT=str(heart), WGANAVI_SUPERVISOR_STACKS=str(manifest))


def test_api_start_cannot_bypass_supervisor(tmp_path):
    manager = StackManager(tmp_path, env={})
    with pytest.raises(PermissionError, match='board_up'):
        manager.start('map', '', True)
    assert manager.proc is None


def test_expired_or_wrong_mode_heartbeat_rejected(tmp_path):
    env = environment(tmp_path)
    check_supervisor(env)
    heart = tmp_path / 'heartbeat'
    heart.chmod(0o644)
    with pytest.raises(PermissionError): check_supervisor(env)
    heart.chmod(0o600)
    heart.write_text(str(time.monotonic() - 3))
    with pytest.raises(PermissionError): check_supervisor(env)
    heart.write_text(str(time.monotonic()))
    env['WGANAVI_SUPERVISOR_PID'] = '999999999'
    with pytest.raises(PermissionError): check_supervisor(env)


def test_stack_group_manifest_persisted_before_start_reply(tmp_path):
    env = environment(tmp_path)
    command = ['bash', '-c', 'trap "exit 0" INT; while true; do sleep .1; done', '--', 'wganavi.launch.py']
    manager = StackManager(tmp_path, launch_cmd=command, env=env, kill_after_s=2)
    try:
        pid = manager.start('map', '', False)
        record = json.loads((tmp_path / 'stack_groups.jsonl').read_text())
        assert record['pid'] == pid and record['supervisor'] == os.getpid()
        assert record['start_ticks'] > 0
    finally:
        manager.stop()
        manager.proc.wait(timeout=4)
