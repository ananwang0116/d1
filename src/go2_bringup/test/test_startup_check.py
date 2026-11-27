"""Offline tests for the start-up checks and the run directory. Run: colcon test --packages-select go2_bringup"""
import os
from pathlib import Path

import pytest
import yaml

from go2_bringup import run_dir, startup_check

GEOMETRY = Path(__file__).resolve().parents[1] / 'config' / 'geometry.yaml'


def test_overlay_detects_old_workspaces(monkeypatch):
    monkeypatch.setenv('AMENT_PREFIX_PATH', f'{Path.home()}/go2_kilo/install/legkilo:/opt/ros/humble')
    r = startup_check.check_overlay()
    assert not r.ok and 'go2_kilo' in r.detail
    monkeypatch.setenv('AMENT_PREFIX_PATH', f'{Path.home()}/go2_v2/install/legkilo:/opt/ros/humble')
    monkeypatch.setenv('CMAKE_PREFIX_PATH', '')
    monkeypatch.setenv('PYTHONPATH', '')
    assert startup_check.check_overlay().ok    # ~/go2_v2 must not match the ~/go2 prefix


def test_lock(tmp_path):
    lock = tmp_path / '.go2.lock'
    assert startup_check.check_lock(lock).ok
    lock.write_text(f'{os.getpid()} now\n')
    assert not startup_check.check_lock(lock).ok          # held by a live pid
    lock.write_text('999999999 then\n')
    r = startup_check.check_lock(lock)
    assert r.ok and r.warn_only                            # stale


def test_map_and_geometry(tmp_path):
    assert not startup_check.check_map(tmp_path).ok
    (tmp_path / 'map.yaml').write_text('x')
    (tmp_path / 'map.pgm').write_text('x')
    assert startup_check.check_map(tmp_path).ok
    assert startup_check.check_geometry(GEOMETRY).ok


def test_run_dir_and_kilo_config(tmp_path):
    run = run_dir.create(tmp_path, 'map', {'mode': 'map'}, GEOMETRY, '')
    assert (run / 'run.yaml').is_file() and (run / 'geometry.yaml').is_file() and (run / 'bag').is_dir()
    (tmp_path / 'src' / 'go2_x').mkdir(parents=True)
    (tmp_path / 'src' / 'go2_x' / 'a.py').write_text('1')
    fp1 = run_dir.source_fingerprint(tmp_path)
    (tmp_path / 'src' / 'go2_x' / 'a.py').write_text('2')
    fp2 = run_dir.source_fingerprint(tmp_path)
    assert fp1['files'] == 1 and fp1['sha256'] != fp2['sha256'] and fp2['newest_file'] == 'src/go2_x/a.py'
    share = tmp_path / 'share'
    (share / 'config').mkdir(parents=True)
    (share / 'config' / 'go2_mid360.yaml').write_text(
        'a: 1\nauto_save_root: /home/an/go2_kilo/maps3d   ## old\nextrinsic_T: [0.0, 0.0, 0.0]\n'
        'extrinsic_R: [1, 0, 0, 0, 1, 0, 0, 0, 1]\nb: 2\n')
    cfg = run_dir.write_kilo_config(run, share, GEOMETRY).read_text()
    assert f'auto_save_root: {run / "kilo"}' in cfg and 'go2_kilo' not in cfg and 'b: 2' in cfg
    assert 'extrinsic_T: [0.2954, 0, 0.097]' in cfg
    rot = yaml.safe_load(cfg)['extrinsic_R']
    assert rot[0] == pytest.approx(-0.506, abs=1e-3) and rot[6] == pytest.approx(0.862, abs=1e-3)   # lidar x axis in base = (-0.506, 0, 0.862) (roll -1.92, pitch -59.59, 2026-11-04; 10-30: (-0.533, 0, 0.846))


def test_legkilo_source_dir_through_file_symlink(tmp_path):
    """--symlink-install links the FILES of share/legkilo/config, not the folder (bug found 2026-10-25)."""
    src = tmp_path / 'src' / 'legkilo'
    (src / 'config').mkdir(parents=True)
    (src / 'config' / 'go2_mid360.yaml').write_text('x')
    share = tmp_path / 'install' / 'legkilo' / 'share' / 'legkilo'
    (share / 'config').mkdir(parents=True)
    (share / 'config' / 'go2_mid360.yaml').symlink_to(src / 'config' / 'go2_mid360.yaml')
    assert run_dir.legkilo_source_dir(share) == src


def test_stack_process_detection():
    yes = [['/usr/bin/python3', '/opt/ros/humble/bin/ros2', 'launch', 'go2_bringup', 'go2.launch.py', 'mode:=nav'],
           ['/usr/bin/python3', '/opt/ros/humble/bin/ros2', 'launch', 'go2_bridge', 'go2_real.launch.py'],
           ['/usr/bin/python3', f'{Path.home()}/go2_kilo/install/go2_bridge/lib/go2_bridge/go2_bridge'],
           [f'{Path.home()}/go2_kilo/install/legkilo/lib/legkilo/legkilo_node', '--config_file', 'x.yaml'],
           ['/opt/ros/humble/lib/slam_toolbox/async_slam_toolbox_node']]
    yes += [['/usr/bin/python3', f'/home/cat/ros2_ws/gonavi/install/{package}/lib/{package}/{node}']
            for package,node in [('go2_per','per_online_map'),('go2_per','per_realtime_evidence'),
                                 ('go2_task','task_realtime')]]
    no = [['/bin/bash', '-c', 'source x && ros2 launch go2_bringup go2.launch.py mode:=nav /opt/ros/humble'],
          ['vim', f'{Path.home()}/go2_v2/install/go2_dev/dev_bridge.py'],
          ['/usr/bin/python3', '/opt/ros/humble/bin/ros2', 'topic', 'echo', '/map'], []]
    assert all(startup_check.is_stack_process(a) for a in yes)
    assert not any(startup_check.is_stack_process(a) for a in no)


def test_cpp_names_match_names_py():
    """mot_nav.cpp types the topic / frame names as string literals; they must be the ones in names.py."""
    import re
    from go2_common import names
    src = (Path(__file__).resolve().parents[2] / 'go2_nav' / 'src' / 'mot_nav.cpp')
    if not src.is_file():                                   # installed tree without sources
        return
    text = src.read_text()
    lit = dict(re.findall(r'const char\* (\w+) = "([^"]+)";', text))
    expect = {'GOAL_TOPIC': names.MOT_NAV_GOAL, 'STATUS_TOPIC': names.MOT_NAV_STATUS, 'PATH_TOPIC': names.MOT_NAV_PATH,
              'CMD_TOPIC': names.MOT_NAV_CMD_VEL, 'NAV_MAP_TOPIC': names.PER_NAV_MAP, 'SCAN_TOPIC': names.PER_OBSTACLE_SCAN,
              'EVENT_TOPIC': names.event_topic('mot'), 'CHECK_SERVICE': names.MOT_NAV_CHECK, 'FRAME_MAP': names.FRAME_MAP,
              'FRAME_BASE_FOOTPRINT': names.FRAME_BASE_FOOTPRINT}
    assert lit == expect
