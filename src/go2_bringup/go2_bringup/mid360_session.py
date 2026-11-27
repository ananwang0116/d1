"""Make sure the Livox Mid360 driver is running on the board - our own manager (2026-11-09), no call into the board owner's scripts.

Called by go2.launch.py before the nodes start (mode map / nav, `mid360:=auto`, the default), so every way of starting the stack
(web console, `ros2 launch`, tools/watch_start.sh, board01.sh) brings the lidar up after a board reboot (the driver is gone after
every power cycle). Where the driver binary does not exist (the desk) nothing happens. Never raises: a failure is reported in the
returned text, and the stack's own `[dev] LINK_UP topic=mid360` shows whether the cloud really arrives.

What it does (the same single-driver rule the board owner's `scripts/mid360_session.py` enforces, written again here so we depend on
no script of theirs):
- scans /proc for `livox_ros_driver2_node` processes;
- exactly one, and it is the project's binary with the project's `driver.params.yaml`  -> left alone ("it may be in use by someone
  else's program"); the owner's own session and ours therefore accept each other's driver;
- any other driver (a legacy / external service, two drivers)                             -> NOT touched and NOT duplicated: reported
  as a conflict (two drivers on one lidar was a real failure of theirs, 2026-11-03);
- none                                                                                    -> started detached (own session, log in
  runs/.mid360_driver.log) from the owner's INSTALLED binary and config, which are only read, never changed, then verified.
A file lock keeps two starters from racing. Only the DRIVER is managed: Leg-KILO and LIO-SAM both read the raw /livox/lidar through
dev_mid360, so the owner's `mid360_lio_adapter` (pre-rotated cloud, Madgwick IMU) is not needed and is neither started nor required.
The owner's project folder is read-only here: its path is the constant below (change it only if the owner moves the project).
"""
import fcntl
import os
import subprocess
import time
from pathlib import Path

LIVOX_ROOT = '/home/cat/go2_navigation'          # the board owner's project (a link to ~/ros2_ws/projects/go2_navigation); READ ONLY
DRIVER_BIN = f'{LIVOX_ROOT}/install/livox_ros_driver2/lib/livox_ros_driver2/livox_ros_driver2_node'
DRIVER_PARAMS = f'{LIVOX_ROOT}/config/drivers/mid360/driver.params.yaml'
DRIVER_NAME = 'livox_ros_driver2_node'


def find_drivers(proc_root='/proc'):
    """Every running livox_ros_driver2_node: [{'pid', 'executable', 'args'}]."""
    found = []
    for entry in Path(proc_root).iterdir():
        if not entry.name.isdigit():
            continue
        try:
            args = [v.decode() for v in (entry / 'cmdline').read_bytes().split(b'\0') if v]
        except (OSError, UnicodeError):
            continue
        if args and Path(args[0]).name == DRIVER_NAME:
            found.append({'pid': int(entry.name), 'executable': str(Path(args[0]).resolve()), 'args': args})
    return found


def is_project_driver(item, binary=DRIVER_BIN, params=DRIVER_PARAMS) -> bool:
    """The project's binary started with the project's parameter file (same test as the owner's session script)."""
    try:
        args = item['args']
        config = Path(args[args.index('--params-file') + 1]).resolve()
    except (ValueError, IndexError):
        return False
    return item['executable'] == str(Path(binary).resolve()) and config == Path(params).resolve()


def classify(drivers, binary=DRIVER_BIN, params=DRIVER_PARAMS) -> str:
    """'none' | 'ok' (one project driver) | 'conflict' (anything else)."""
    if not drivers:
        return 'none'
    return 'ok' if len(drivers) == 1 and is_project_driver(drivers[0], binary, params) else 'conflict'


def start_command(root=LIVOX_ROOT, binary=DRIVER_BIN, params=DRIVER_PARAMS):
    """A shell that loads ROS and the owner's installed workspace (libraries, message types) and execs the driver."""
    return ['bash', '-c', f'source /opt/ros/humble/setup.bash && source {root}/install/setup.bash && '
                          f'exec {binary} --ros-args --params-file {params}']


def ensure(binary=DRIVER_BIN, params=DRIVER_PARAMS, root=LIVOX_ROOT, proc_root='/proc', spawn=subprocess.Popen, sleep=time.sleep,
           state_dir=None, wait_s=8.0) -> str:
    if not os.path.isfile(binary):
        return 'skipped: no driver here'
    try:
        state = Path(state_dir) if state_dir else Path(os.environ.get('GO2_WS', '.')) / 'runs'
        state.mkdir(parents=True, exist_ok=True)
        with (state / '.mid360_driver.lock').open('w') as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            what = classify(find_drivers(proc_root), binary, params)
            if what == 'ok':
                return 'already running (left alone)'
            if what == 'conflict':
                return ('conflict: another livox driver is running (not the project binary with its parameter file, or two of them); '
                        'refusing to start a second one - stop it first')
            env = os.environ.copy()
            env.update(ROS_DOMAIN_ID=os.environ.get('ROS_DOMAIN_ID', '24'), ROS_LOCALHOST_ONLY='0', RMW_IMPLEMENTATION='rmw_fastrtps_cpp')
            with (state / '.mid360_driver.log').open('ab') as log:
                child = spawn(start_command(root, binary, params), env=env, stdin=subprocess.DEVNULL, stdout=log,
                              stderr=subprocess.STDOUT, start_new_session=True)
            waited = 0.0
            while waited < wait_s:
                sleep(1.0)
                waited += 1.0
                if child.poll() is not None:
                    return f'start failed (exit {child.returncode}): see {state}/.mid360_driver.log'
                if classify(find_drivers(proc_root), binary, params) == 'ok':
                    return 'started'
            return f'start did not bring it up within {wait_s:.0f} s: see {state}/.mid360_driver.log'
    except Exception as e:            # missing /proc entry, no permission, ...
        return f'failed: {type(e).__name__}: {str(e)[:80]}'
