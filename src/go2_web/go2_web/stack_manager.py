"""Start / stop the go2_v3 stack from the web console (no ROS, tested offline).

The stack = `ros2 launch go2_bringup go2.launch.py mode:=map|nav ... web:=false`, run as the child of the web server in its
OWN session (new session leader: its pid is its process-group id, no race with `$!`). Stopping = SIGINT to that group (same
as Ctrl-C), SIGKILL after kill_after_s, then the leftovers check stays the user's (docs/01 "停止"). Never signals our own group.
All start-up checks (processes, lock, network, map) are the launch's own: a refusal shows up as the launch's last lines.
"""
import os
import signal
import stat
import subprocess
import threading
import time
import uuid
from pathlib import Path

MODES = ('map', 'nav', 'realtime')
TAIL_LINES = 8


class StackManager:
    def __init__(self, ws, launch_cmd=None, env=None, kill_after_s=20.0):
        self.ws = Path(ws)
        self.launch_cmd = launch_cmd or ['ros2', 'launch', 'go2_bringup', 'wganavi.launch.py']
        self.env = dict(env if env is not None else os.environ)
        self.kill_after_s = kill_after_s
        self.proc = None
        self.mode = self.map = ''
        self.enable_motion = False
        self.log = None
        self.started = 0.0
        self.stopping = False
        self.killed = False
        self.lock = threading.Lock()
        self.session_id = ''

    def alive(self):
        return self.proc is not None and self.proc.poll() is None

    def start(self, mode, map_name, enable_motion, offline=False):
        with self.lock:
            if self.alive():
                raise PermissionError('the stack is already running (stop it first)')
            if mode not in MODES:
                raise ValueError(f'mode {mode!r} must be one of {MODES}')
            if mode == 'nav' and not (self.ws / 'maps' / map_name / 'map.yaml').is_file():
                raise ValueError(f'map {map_name!r} not found')
            if mode == 'realtime' and 'slam:=liosam' in self.launch_cmd:
                raise ValueError('实时导航目前只支持 KILO；外部 LIO 请使用原建图/导航入口')
            if type(enable_motion) is not bool:
                raise ValueError('enable_motion must be a boolean')
            if 'wganavi.launch.py' in self.launch_cmd:
                check_supervisor(self.env)
            logdir = self.ws / 'runs' / '_web'
            logdir.mkdir(parents=True, exist_ok=True)
            self.log = logdir / f'launch_{time.strftime("%Y%m%d_%H%M%S")}_{mode}_{uuid.uuid4().hex[:8]}.log'
            cmd = self.launch_cmd + [f'mode:={mode}', f'enable_motion:={"true" if enable_motion else "false"}', 'web:=false']
            if mode == 'nav':
                cmd.append(f'map:={map_name}')
            if offline:
                cmd.append('offline:=true')
            self.session_id = uuid.uuid4().hex
            self.proc = subprocess.Popen(cmd, cwd=self.ws, env=self.env, stdin=subprocess.DEVNULL, stdout=open(self.log, 'wb'),
                                         stderr=subprocess.STDOUT, start_new_session=True)
            if 'wganavi.launch.py' in self.launch_cmd:
                try:
                    record_stack(self.env, self.proc.pid)
                except Exception:
                    os.killpg(self.proc.pid, signal.SIGINT)
                    raise
            self.mode, self.map, self.enable_motion = mode, map_name if mode == 'nav' else '', bool(enable_motion)
            self.started, self.stopping, self.killed = time.time(), False, False
            return self.proc.pid

    def stop(self):
        """SIGINT to the group now; a thread escalates to SIGKILL. Returns immediately."""
        with self.lock:
            if not self.alive() or self.stopping:
                return False
            pgid = self.proc.pid
            if pgid == os.getpgrp():
                raise RuntimeError('refusing to signal our own process group')
            self.stopping = True
            # ros2 launch forwards SIGINT to each child itself. Signalling the
            # whole group here would deliver it twice and interrupt map export.
            if self.launch_cmd[:2] == ['ros2', 'launch']:
                self.proc.send_signal(signal.SIGINT)
            else:
                os.killpg(pgid, signal.SIGINT)
        threading.Thread(target=self._escalate, args=(self.proc, pgid), daemon=True).start()
        return True

    def _escalate(self, proc, pgid):
        try:
            proc.wait(timeout=self.kill_after_s)
        except subprocess.TimeoutExpired:
            self.killed = True
            try:
                os.killpg(pgid, signal.SIGKILL)
            except ProcessLookupError:
                pass

    def tail(self):
        if not self.log or not self.log.is_file():
            return []
        lines = self.log.read_text(errors='replace').splitlines()
        return [ln[:220] for ln in lines if ln.strip()][-TAIL_LINES:]

    def log_has(self, text):
        return bool(self.log and self.log.is_file() and text in self.log.read_text(errors='replace'))

    def status(self):
        alive = self.alive()
        if alive:
            state = 'stopping' if self.stopping else 'starting'
        elif self.proc is None:
            state = 'idle'
        elif self.stopping or self.proc.returncode == 0:
            state = 'idle'
        else:
            state = 'failed'
        return {'session_id': self.session_id if alive else '', 'state': state, 'mode': self.mode if alive else '', 'map': self.map if alive else '',
                'enable_motion': self.enable_motion if alive else False, 'pid': self.proc.pid if alive else 0,
                'since': self.started, 'returncode': None if alive or self.proc is None else self.proc.returncode,
                'killed': self.killed, 'release_warning': bool(not alive and self.log_has('Release ACK/state not confirmed')),
                'tail': self.tail() if (state != 'idle' or self.killed) else [],
                'log': str(self.log) if self.log else ''}

    def run_dir(self):
        """runs/<time>_<mode> made by this start (the newest one after it)."""
        found = sorted(p for p in (self.ws / 'runs').glob(f'*_{self.mode}') if p.stat().st_mtime >= self.started - 2) if self.mode else []
        return found[-1] if found else None


def check_supervisor(env):
    """Evidence must be fresh and belong to a live ancestor, even for observe mode.

    Stack API requests cannot bypass the board session's exclusive prepare step.
    SDK performs its independent checks before issuing any hardware command.
    """
    try:
        if env.get('WGANAVI_EXCLUSIVE_CHECKED') != '1':
            raise ValueError('exclusive prepare missing')
        supervisor = int(env['WGANAVI_SUPERVISOR_PID'])
        if supervisor <= 1:
            raise ValueError('invalid supervisor')
        pid = os.getpid()
        seen = set()
        while pid != supervisor:
            if pid <= 1 or pid in seen:
                raise ValueError('supervisor is not a live ancestor')
            seen.add(pid)
            text = Path('/proc', str(pid), 'stat').read_text()
            pid = int(text[text.rfind(')') + 2:].split()[1])
        os.kill(supervisor, 0)
        path = Path(env['WGANAVI_SUPERVISOR_HEARTBEAT'])
        with path.open() as stream:
            info = os.fstat(stream.fileno())
            if not stat.S_ISREG(info.st_mode) or info.st_uid != os.getuid() or stat.S_IMODE(info.st_mode) != 0o600:
                raise ValueError('heartbeat ownership/mode invalid')
            age = time.monotonic() - float(stream.read())
        if not 0 <= age <= 2.:
            raise ValueError('supervisor heartbeat expired')
    except (OSError, ValueError, KeyError) as exc:
        raise PermissionError('请通过 tools/board_up.sh 启动受监督的 Web 会话：' + str(exc)) from exc


def record_stack(env, pid):
    """Persist ownership before the HTTP reply so supervisor death races stay bounded."""
    import json
    path = Path(env['WGANAVI_SUPERVISOR_STACKS'])
    with path.open('a') as stream:
        info = os.fstat(stream.fileno())
        if info.st_uid != os.getuid() or stat.S_IMODE(info.st_mode) != 0o600:
            raise PermissionError('invalid stack manifest')
        text = Path('/proc', str(pid), 'stat').read_text()
        fields = text[text.rfind(')') + 2:].split()
        stream.write(json.dumps({'pid': pid, 'start_ticks': int(fields[19]),
                                 'supervisor': int(env['WGANAVI_SUPERVISOR_PID'])}) + '\n')
        stream.flush()
        os.fsync(stream.fileno())
