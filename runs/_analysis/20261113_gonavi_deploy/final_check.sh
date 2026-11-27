#!/bin/bash
set -eo pipefail
cd /home/cat/ros2_ws/gonavi
source ./go2_env_board.sh
timeout --kill-after=3s 15s python3 -m go2_bringup.startup_check --mode map --iface eth1 2>&1 | tee runs/deploy_map_preflight.log
python3 - <<'PY'
import subprocess
from pathlib import Path
for binary in ('install/legkilo/lib/legkilo/legkilo_node', 'install/go2_nav/lib/go2_nav/mot_nav'):
    info=subprocess.run(['file', '-L', binary], capture_output=True, text=True, check=True)
    print(info.stdout.strip())
    assert 'aarch64' in info.stdout
    linked=subprocess.run(['ldd', binary], capture_output=True, text=True, check=True)
    assert 'not found' not in linked.stdout, linked.stdout
    print('DYNAMIC_LIBRARIES_OK', binary)
ws=Path.cwd()
old=Path('/home/cat/ros2_ws/go2_v3')
bad=[]
for p in ws.rglob('*'):
    if p.is_symlink() and old in p.resolve().parents:
        bad.append(str(p))
assert not bad, bad
assert not old.exists()
print('NO_SYMLINK_DEPENDENCY_ON_REMOVED_GO2_V3')
programs=[]
for proc in Path('/proc').glob('[0-9]*'):
    try:
        args=[x.decode() for x in (proc/'cmdline').read_bytes().split(b'\0') if x]
        program=args[1] if args and 'python' in Path(args[0]).name and len(args)>1 else args[0] if args else ''
        if str(ws/'install')+'/' in program or args[1:3]==['-m','go2_dev.lowstate_reader']:
            programs.append((proc.name, program))
    except (OSError,UnicodeError):
        pass
assert not programs, programs
print('NO_DEPLOYMENT_ROBOT_PROCESSES_LEFT')
PY
