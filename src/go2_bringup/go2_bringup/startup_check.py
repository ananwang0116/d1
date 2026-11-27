"""Checks that run BEFORE any node starts (spec 10). All must pass or the launch refuses to start.

Also usable alone: `ros2 run go2_bringup go2_check [--mode map|nav] [--offline] [--map <name>]`.
Old workspaces (~/go2, ~/go2_kilo) are checked on purpose: their stacks use the same ROS_DOMAIN_ID and
node names (go2_bridge, legkilo_node), and a sourced old overlay silently shadows our packages.
"""
import argparse
import os
import shutil
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

from go2_common import geometry

DOG_IP = '192.168.123.161'
OLD_WORKSPACES = (Path.home() / 'go2', Path.home() / 'go2_kilo')
# Processes that mean "a robot stack is already running" (ours or an old workspace's).
STACK_PATTERNS = ('dev_bridge', 'legkilo_node', 'lio_bridge', 'mot_nav', 'per_map', 'web_server', 'go2_bridge', 'loc_kilo_pose', 'nav_guard', 'nav_perception',
                  'per_online_map', 'per_realtime_evidence', 'task_realtime',
                  'slam_toolbox', 'controller_server', 'planner_server', 'bt_navigator',
                  'robot_state_publisher', 'map_server', 'lifecycle_manager',
                  'go2_bringup go2.launch.py', 'go2_real.launch.py', 'real.launch.py')


@dataclass
class Result:
    name: str
    ok: bool
    detail: str
    warn_only: bool = False

    def line(self) -> str:
        tag = 'OK  ' if self.ok else ('WARN' if self.warn_only else 'FAIL')
        return f'[run] CHECK {tag} {self.name}: {self.detail}'


def check_python() -> Result:
    exe = sys.executable
    bad = 'conda' in exe or 'miniconda' in exe
    return Result('python', not bad, exe + (' (conda python cannot load cyclonedds: conda deactivate)' if bad else ''))


def check_overlay() -> Result:
    """No old workspace on AMENT_PREFIX_PATH / PYTHONPATH (it would shadow go2_description, legkilo, ...)."""
    hits = []
    for var in ('AMENT_PREFIX_PATH', 'CMAKE_PREFIX_PATH', 'PYTHONPATH'):
        for entry in os.environ.get(var, '').split(':'):
            for old in OLD_WORKSPACES:
                if entry == str(old) or entry.startswith(str(old) + '/'):
                    hits.append(f'{var} has {entry}')
    if hits:
        return Result('overlay', False, '; '.join(hits) + ' -> open a new terminal and source only ~/go2_v2/go2_env.sh')
    return Result('overlay', True, 'no old workspace sourced')


def check_ros_env() -> Result:
    domain = os.environ.get('ROS_DOMAIN_ID', '')
    rmw = os.environ.get('RMW_IMPLEMENTATION', '')
    ok = domain != '' and rmw == 'rmw_fastrtps_cpp'
    return Result('ros_env', ok, f'ROS_DOMAIN_ID={domain or "(unset)"} RMW_IMPLEMENTATION={rmw or "(unset)"}'
                  + ('' if ok else ' -> source ~/go2_v2/go2_env.sh'))


def check_network(iface: str) -> Result:
    carrier = Path(f'/sys/class/net/{iface}/carrier')
    try:
        up = carrier.read_text().strip() == '1'
    except OSError:
        return Result('network', False, f'{iface} does not exist')
    if not up:
        return Result('network', False, f'{iface} carrier=0 (cable unplugged or dog off)')
    try:
        route = subprocess.run(['ip', 'route', 'get', DOG_IP], capture_output=True, text=True, timeout=3).stdout
    except (OSError, subprocess.SubprocessError) as e:
        return Result('network', False, f'ip route failed: {e}')
    ok = f'dev {iface}' in route
    return Result('network', ok, f'{iface} carrier=1, route to {DOG_IP}: ' + (route.split('\n')[0].strip() or '(none)'))


def _ancestors() -> set:
    pids, pid = set(), os.getpid()
    while pid > 1:
        pids.add(pid)
        try:
            stat = Path(f'/proc/{pid}/stat').read_text()
            pid = int(stat.rsplit(')', 1)[1].split()[1])
        except (OSError, ValueError, IndexError):
            break
    return pids


def is_stack_process(argv: list) -> bool:
    """True when the PROGRAM (argv[0], or the script for python) is an installed ROS program and the command line
    names a robot-stack part. A shell or editor whose command line merely mentions go2.launch.py does not count
    (false positive 2026-10-25: our own bash -c "... ros2 launch go2_bringup go2.launch.py ...")."""
    if not argv:
        return False
    prog = argv[0]
    if Path(prog).name.startswith('python') and len(argv) > 1:
        prog = argv[1]
    if '/install/' not in prog and '/opt/ros/' not in prog:
        return False
    cmd = ' '.join(argv)
    return any(p in cmd for p in STACK_PATTERNS)


def running_stacks() -> list:
    """(pid, command line) of every process that looks like a robot stack, excluding this process and its parents."""
    mine = _ancestors()
    found = []
    for proc in Path('/proc').iterdir():
        if not proc.name.isdigit() or int(proc.name) in mine:
            continue
        try:
            argv = [a.decode(errors='replace') for a in (proc / 'cmdline').read_bytes().split(b'\0') if a]
        except OSError:
            continue
        if is_stack_process(argv):
            found.append((int(proc.name), ' '.join(argv)[:200]))
    return found


def check_processes() -> Result:
    found = running_stacks()
    if not found:
        return Result('processes', True, 'no robot stack running (go2_v2 or old workspaces)')
    detail = '; '.join(f'pid {pid}: {cmd}' for pid, cmd in found[:6])
    return Result('processes', False, f'{len(found)} stack process(es) already running: {detail} '
                  '-> ask before stopping them; never start a second stack')


def check_lock(lock: Path) -> Result:
    if not lock.exists():
        return Result('lock', True, f'{lock} free')
    try:
        pid = int(lock.read_text().split()[0])
    except (OSError, ValueError, IndexError):
        return Result('lock', True, f'{lock} unreadable, treated as stale', warn_only=True)
    if Path(f'/proc/{pid}').exists():
        return Result('lock', False, f'{lock} held by running pid {pid}')
    return Result('lock', True, f'{lock} stale (pid {pid} gone), will be replaced', warn_only=True)


def check_geometry(path: Path) -> Result:
    try:
        problems = geometry.check(geometry.load(path))
    except (OSError, ValueError) as e:
        return Result('geometry', False, f'{path}: {e}')
    return Result('geometry', not problems, f'{path}: ' + ('nesting holds' if not problems else '; '.join(problems)))


def check_map(map_dir: Path) -> Result:
    need = [map_dir / 'map.yaml', map_dir / 'map.pgm']
    missing = [str(p) for p in need if not p.is_file()]
    return Result('map', not missing, f'{map_dir}: ' + ('2D map present' if not missing else 'missing ' + ', '.join(missing)))


def _dir_size_gb(d: Path) -> float:
    total = 0
    for p in d.rglob('*'):
        try:
            if p.is_file() and not p.is_symlink():
                total += p.stat().st_size
        except OSError:
            pass
    return total / 1e9


def check_disk(runs: Path, min_free_gb: float, bag_budget_gb: float) -> list:
    runs.mkdir(parents=True, exist_ok=True)
    free = shutil.disk_usage(runs).free / 1e9
    used = _dir_size_gb(runs)
    return [Result('disk', free >= min_free_gb, f'{free:.1f} GB free (need {min_free_gb:.1f})'),
            Result('bag_budget', used <= bag_budget_gb, f'runs/ uses {used:.1f} GB of {bag_budget_gb:.1f} GB '
                   '(nothing is deleted automatically)', warn_only=True)]


def run_all(ws: Path, mode: str, offline: bool, iface: str, map_dir: Path, geometry_file: Path,
            min_free_gb: float = 5.0, bag_budget_gb: float = 10.0) -> list:
    results = [check_python(), check_overlay(), check_ros_env()]
    results.append(Result('network', True, 'skipped (offline:=true)', warn_only=True) if offline else check_network(iface))
    results += [check_processes(), check_lock(ws / 'runs' / '.go2.lock'), check_geometry(geometry_file)]
    if mode == 'nav':
        results.append(check_map(map_dir))
    results += check_disk(ws / 'runs', min_free_gb, bag_budget_gb)
    return results


def failures(results) -> list:
    return [r for r in results if not r.ok and not r.warn_only]


def workspace_root() -> Path:
    env = os.environ.get('GO2_WS', '')
    if env:
        return Path(env)
    from ament_index_python.packages import get_package_share_directory
    return Path(get_package_share_directory('go2_bringup')).parents[3]   # <ws>/install/go2_bringup/share/go2_bringup


def main(argv=None):
    ap = argparse.ArgumentParser(description='go2_v2 start-up checks (read-only)')
    ap.add_argument('--mode', default='map', choices=('check', 'map', 'nav', 'realtime'))
    ap.add_argument('--offline', action='store_true', help='skip the network check (desk tests without the dog)')
    ap.add_argument('--iface', default='eno1')
    ap.add_argument('--map', default='my_map_merged')
    a = ap.parse_args(argv)
    ws = workspace_root()
    geometry_file = Path(os.environ.get('GO2_GEOMETRY_FILE', ws / 'src/go2_bringup/config/geometry.yaml'))
    results = run_all(ws, a.mode, a.offline, a.iface, ws / 'maps' / a.map, geometry_file)
    for r in results:
        print(r.line())
    bad = failures(results)
    print(f'[run] CHECK {"PASS" if not bad else "FAIL"} failed={len(bad)}')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
