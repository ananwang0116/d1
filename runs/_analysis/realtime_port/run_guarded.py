"""Task-local owned build/test supervisor; not a robot runtime watchdog."""
import argparse
import os
import signal
import subprocess
import time

p = argparse.ArgumentParser()
p.add_argument('--seconds', type=float, required=True)
p.add_argument('--log', required=True)
p.add_argument('command', nargs=argparse.REMAINDER)
a = p.parse_args()
command = a.command[1:] if a.command[:1] == ['--'] else a.command
started = time.monotonic()
with open(a.log, 'w') as log:
    child = subprocess.Popen(command, stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    print('WATCH_START pid=%s deadline=%ss log=%s' % (child.pid, a.seconds, a.log), flush=True)
    try:
        while child.poll() is None:
            elapsed = time.monotonic() - started
            if elapsed >= a.seconds:
                raise TimeoutError('task deadline exceeded')
            try:
                child.wait(timeout=min(10, a.seconds - elapsed))
            except subprocess.TimeoutExpired:
                print('WATCH_ALIVE pid=%s elapsed=%.1fs' % (child.pid, time.monotonic()-started), flush=True)
        result = child.returncode
    except (TimeoutError, KeyboardInterrupt) as error:
        print('WATCH_STOP', error, flush=True)
        result = 124
    finally:
        if child.poll() is None:
            os.killpg(child.pid, signal.SIGTERM)
            try:
                child.wait(timeout=10)
            except subprocess.TimeoutExpired:
                os.killpg(child.pid, signal.SIGKILL)
                child.wait()
        remaining = subprocess.run(['ps', '-o', 'pid,pgid,stat,args', '-g', str(child.pid)], capture_output=True, text=True)
        print('OWN_GROUP_AFTER\n'+remaining.stdout, flush=True)
print('WATCH_EXIT code=%s elapsed=%.1fs' % (result, time.monotonic()-started), flush=True)
with open(a.log) as log:
    print(''.join(log.readlines()[-18:]), flush=True)
raise SystemExit(result)
