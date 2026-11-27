import os
import signal
import subprocess
import time
from pathlib import Path

ws = Path('/home/cat/ros2_ws/gonavi')
os.chdir(ws)
log = ws / 'runs/_updates/20261113_realtime_deploy/build.log'
log.parent.mkdir(parents=True,exist_ok=True)
command = ['bash', '-c', 'source ./go2_env_board.sh && MAKEFLAGS=-j2 colcon build --symlink-install --base-paths src --packages-select go2_per go2_task go2_web go2_bringup --parallel-workers 2 --event-handlers console_direct+']
start = time.monotonic()
child = None
with log.open('w') as output:
    try:
        child = subprocess.Popen(command, stdout=output, stderr=subprocess.STDOUT, start_new_session=True)
        print(f'BUILD_START pid={child.pid} timeout=600s log={log}', flush=True)
        while child.poll() is None:
            elapsed = time.monotonic() - start
            disk = os.statvfs(ws)
            free = disk.f_bavail * disk.f_frsize / 2**30
            print(f'BUILD_HEARTBEAT elapsed={elapsed:.0f}s free_gib={free:.2f} log_bytes={log.stat().st_size}', flush=True)
            if elapsed > 600 or free < 0.7:
                raise RuntimeError('build time or disk budget exceeded')
            time.sleep(15)
        result = child.returncode
        print(f'BUILD_EXIT code={result} elapsed={time.monotonic()-start:.0f}s', flush=True)
    finally:
        if child is not None and child.poll() is None:
            os.killpg(child.pid, signal.SIGTERM)
            try:
                child.wait(timeout=10)
            except subprocess.TimeoutExpired:
                os.killpg(child.pid, signal.SIGKILL)
                child.wait()
        if child is not None:
            check = subprocess.run(['ps', '-o', 'pid,pgid,stat,args', '-g', str(child.pid)], capture_output=True, text=True)
            print('OWN_GROUP_AFTER_BUILD\n' + check.stdout, flush=True)
print('\n'.join(log.read_text(errors='replace').splitlines()[-24:]), flush=True)
raise SystemExit(result)
