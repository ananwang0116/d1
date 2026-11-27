#!/usr/bin/env python3
"""Exclusive board Web console supervisor. No automatic goals or vendor restart."""
import argparse
import ctypes
import fcntl
import json
import os
from pathlib import Path
import signal
import shutil
import socket
import stat
import subprocess
import sys
import tempfile
import threading
import time
import urllib.request

from control_board import BoardOps
from control_c60120 import BoardOps60120
from control_transition import prepare

ROOT = Path(__file__).resolve().parent.parent
STOP = False

TERMINAL_EVENTS = {
    'PREPARE_BEGIN': '正在准备运行环境', 'VENDOR_STOPPED': '原有控制程序已停止',
    'WEB_START': '控制页面已启动', 'WEB_READY': '页面已连接，请选择模式并启动',
    'AUTO_START_REQUESTED': '正在启动雷达、机身惯导、建图和控制',
    'READY': '所选系统已就绪',
    'STACK_GROUP_OWNED': '已登记本次导航进程', 'SESSION_ERROR': '运行异常',
    'STATIONARY_PROBE_DONE': '零速检查已结束', 'MODE_SWITCH_REQUESTED': '正在切换通用模式',
    'WEB_EXIT': '控制页面已退出', 'SESSION_END': '本次会话已结束',
    'STACK_STOP_API_UNAVAILABLE': '页面停止接口未应答，正在通过进程监督退出',
    'WEB_INTERRUPT_TIMEOUT': '等待正常退出超时，正在结束本次进程',
    'STACK_GROUP_ESCALATE': '正在结束尚未退出的本次导航进程',
    'STACK_GROUP_REMAINS': '本次导航进程仍未完全退出',
    'STACK_CLEANUP_FAILED': '本次导航进程清理失败',
    'SDK_CONNECTION_REMAINS': '控制连接尚未退出', 'SDK_RELEASE_UNCONFIRMED': 'SDK 释放确认未收到，请查看本次运行日志', 'FINAL_CHECK_FAILED': '退出核查失败',
    'MANIFEST_READ_FAILED': '进程归属记录读取失败',
    'LEASE_REVOKE_WRITE_FAILED': '控制心跳停止失败',
    'SHUTDOWN_HEARTBEAT_FAILED': '退出期间控制心跳更新失败',
    'HEARTBEAT_THREAD_EXIT_TIMEOUT': '控制心跳线程退出超时',
    'HEALTH_THREAD_EXIT_TIMEOUT': '健康检查线程退出超时',
    'STALE_LOCK_RECOVERED': '已清理上次异常退出遗留的启动锁',
    'APP_CONTROL_BLOCKED': 'APP 持有机器狗控制权，实时导航未启动；请退出 APP 并释放控制权后重试',
}


def terminal_message(kind, fields):
    text = TERMINAL_EVENTS.get(kind, '运行状态已更新')
    labels = {'run': '记录目录', 'url': '网页', 'pid': '进程号', 'code': '返回码',
              'reason': '原因', 'warning': '提示'}
    details = [f'{label}：{fields[key]}' for key, label in labels.items() if key in fields]
    if kind == 'SESSION_END' and fields.get('failed'):
        details.append('存在异常，详见本次记录')
    return '[运行] ' + text + ('；' + '；'.join(details) if details else '')


def app_control_log_update(path, state):
    """Read only new launch output; keep the split marker across reads."""
    marker = b'APP holds control; takeover refused'
    try:
        with path.open('rb') as stream:
            stream.seek(state.get('offset', 0))
            chunk = stream.read(65536)
            state['offset'] = stream.tell()
    except OSError:
        return False
    data = state.get('tail', b'') + chunk
    state['tail'] = data[-(len(marker) - 1):]
    return marker in data


class DirectStart:
    """Observe a user-requested stack; opening the page never starts one."""
    def __init__(self, send=None, event=None, clock=time.monotonic):
        self.event = event or (lambda *args, **kwargs: None)
        self.clock = clock
        self.started = None
        self.ready = False

    def update(self, state):
        stack = state.get('stack') or {}
        if stack.get('state') == 'failed':
            raise RuntimeError('导航启动失败，请查看本次启动记录')
        if not stack.get('pid'):
            self.started = None
            self.ready = False
            return False
        if self.started is None:
            self.started = self.clock()
        healthy = (stack.get('state') == 'running' and
                   (not stack.get('enable_motion') or (state.get('dev') or {}).get('fault') is False) and
                   (state.get('loc') or {}).get('state') in ('OK', 'DEGRADED') and
                   (stack.get('mode') != 'realtime' or (state.get('realtime') or {}).get('healthy') is True))
        if healthy:
            self.ready = True
        if not self.ready and self.clock() - self.started > 60:
            raise RuntimeError('系统在 60 秒内未就绪，请查看建图和控制状态')
        return healthy


def on_signal(signum, frame):
    global STOP
    STOP = True


def descendant(pid, ancestor, proc=Path('/proc')):
    """Verify current ancestry; unknown/reused/dead process identities fail closed."""
    seen = set()
    try:
        while pid != ancestor:
            if pid <= 1 or pid in seen:
                return False
            seen.add(pid)
            text = (proc / str(pid) / 'stat').read_text()
            pid = int(text[text.rfind(')') + 2:].split()[1])
        return True
    except (OSError, ValueError, IndexError):
        return False


def check_conflicts(state, supervisor):
    if (state['mapping_active'] or state['mapping_process'] or state['mapping_pgo_process'] or
        state['vendor_teleop_enabled'] or state['tracker_running'] or state['orchestrator_running'] or
        state['motion_service'] != 'inactive' or state['bridge_pids']):
        raise RuntimeError('厂家控制或建图源恢复，结束本次会话')
    if state['sdk_connections'] > 1 or any(not descendant(pid, supervisor) for pid in state['sdk_connection_pids']):
        raise RuntimeError('出现无法归属的 SDK 连接，结束本次会话')


def api(path, body=None, timeout=2):
    data = None if body is None else json.dumps(body).encode()
    req = urllib.request.Request('http://127.0.0.1:10086' + path, data=data,
                                 headers={'Content-Type': 'application/json', 'X-Go2': '1'})
    with urllib.request.urlopen(req, timeout=timeout) as response:
        return json.load(response)


def child_parent_death(parent):
    # Called before any supervisor thread exists, in the forked Web child only.
    # Web's SIGINT handler executes its finally and stops its separate launch group.
    libc = ctypes.CDLL(None, use_errno=True)
    if libc.prctl(1, signal.SIGINT, 0, 0, 0) != 0:
        os._exit(126)
    if os.getppid() != parent:
        os._exit(125)


def stop_web(child, event):
    if child.poll() is None:
        child.send_signal(signal.SIGINT)
        try:
            child.wait(timeout=75)
        except subprocess.TimeoutExpired:
            event('WEB_INTERRUPT_TIMEOUT')
            child.terminate()
            try:
                child.wait(timeout=5)
            except subprocess.TimeoutExpired:
                child.kill()
                child.wait(timeout=3)
    return child.returncode



def process_identity(pid):
    text = Path('/proc', str(pid), 'stat').read_text()
    fields = text[text.rfind(')') + 2:].split()
    return int(fields[2]), int(fields[19])  # process group, start ticks


def recover_stale_launch_lock(workspace):
    """Only remove our generated lock after proving the recorded group is gone."""
    path = Path(workspace) / 'runs/.go2.lock'
    try:
        info = path.lstat()
    except FileNotFoundError:
        return None
    if not stat.S_ISREG(info.st_mode) or info.st_uid != os.getuid():
        raise RuntimeError('启动锁身份异常，拒绝清理')
    try:
        pid, ticks = [int(x) for x in path.read_text().split()]
        if pid <= 1 or ticks <= 0:
            raise ValueError()
    except ValueError as exc:
        raise RuntimeError('旧启动锁没有完整进程身份，需人工核对') from exc
    try:
        _, actual = process_identity(pid)
    except FileNotFoundError:
        actual = None
    if actual == ticks:
        raise RuntimeError('原导航进程仍在运行，请在其原终端退出')
    try:
        os.killpg(pid, 0)
    except ProcessLookupError:
        pass
    else:
        raise RuntimeError('原导航进程组尚未完全退出，拒绝清理启动锁')
    if path.lstat().st_ino != info.st_ino:
        raise RuntimeError('启动锁在核查期间发生变化，拒绝清理')
    evidence = path.read_text()
    path.unlink()
    return evidence


def stop_owned_launch(group, start_ticks, event):
    """Group came from our Web's API while its verified leader was our descendant.

    PID reuse is rejected. When the original group leader is gone but its group
    still exists, Linux keeps the group ID reserved until its last child exits.
    """
    try:
        pgid, ticks = process_identity(group)
        if pgid != group or ticks != start_ticks:
            raise RuntimeError('launch PID 身份已变化，拒绝信号')
    except FileNotFoundError:
        pass
    for sig, budget in ((signal.SIGINT, 60), (signal.SIGTERM, 10), (signal.SIGKILL, 3)):
        try:
            os.killpg(group, sig)
        except ProcessLookupError:
            return True
        end = time.monotonic() + budget
        while time.monotonic() < end:
            try:
                os.killpg(group, 0)
            except ProcessLookupError:
                return True
            time.sleep(.1)
        event('STACK_GROUP_ESCALATE', pgid=group, signal=int(sig))
    return False

def main():
    global STOP
    parser = argparse.ArgumentParser()
    parser.add_argument('--dry-run', action='store_true')
    parser.add_argument('--probe-only', action='store_true', help='零速 SDK 接管、等待、释放验证；不接受运动命令')
    parser.add_argument('--prepare-general-mode', action='store_true', help='仅用于 probe：显式切换通用模式，可能调整机身姿态')
    args = parser.parse_args()
    if args.prepare_general_mode and not args.probe_only:
        parser.error('--prepare-general-mode requires --probe-only')
    machine_id = Path('/etc/machine-id').read_text().strip()
    ops = BoardOps60120() if machine_id == '5dbfb12414a3456d9014d88183e338b1' else BoardOps()
    if args.dry_run:
        print(json.dumps(ops.snapshot(), ensure_ascii=False, indent=2))
        return 0
    if os.getuid() == 0:
        raise RuntimeError('请用 robot 用户启动')
    if not sys.stdin.isatty():
        raise RuntimeError('请在可交互终端中运行，保持终端开启')
    # Fail before changing any vendor state if port/overlay is not available.
    with socket.socket() as probe:
        probe.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        probe.bind(('0.0.0.0', 10086))
    prefixes = {}
    for package in ('go2_web', 'go2_bringup', 'wganavi_sdk'):
        prefixes[package] = Path(subprocess.check_output(['ros2', 'pkg', 'prefix', package], text=True, timeout=8).strip())
    web_executable = prefixes['go2_web'] / 'lib/go2_web/web_server'
    sdk_executable = prefixes['wganavi_sdk'] / 'lib/wganavi_sdk/dev_bridge'
    for executable in (web_executable, sdk_executable):
        if not executable.is_file() or not os.access(executable, os.X_OK):
            raise RuntimeError('缺少实际可执行文件：' + str(executable))
    locks = []
    for name in ('control', 'sensors'):
        stream = open(Path(tempfile.gettempdir()) / f'wganavi-{name}-{os.getuid()}.lock', 'a+')
        try:
            fcntl.flock(stream, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            stream.close()
            raise RuntimeError('已有 wganavi 控制或传感器会话，请先在原终端 Ctrl+C')
        locks.append(stream)
    for sig in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):
        signal.signal(sig, on_signal)
    (ROOT / 'runs').mkdir(exist_ok=True)
    run = Path(tempfile.mkdtemp(prefix='web_session_', dir=ROOT / 'runs'))
    manifest = run / 'stack_groups.jsonl'
    manifest.touch(mode=0o600, exist_ok=False)
    heartbeat = run / 'supervisor.heartbeat'
    fd = os.open(heartbeat, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
    os.close(fd)
    def write_heartbeat(value):
        pending = heartbeat.with_suffix('.next')
        fd = os.open(pending, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
        with os.fdopen(fd, 'w') as stream:
            stream.write(str(value))
        os.replace(pending, heartbeat)
    log = (run / 'session.jsonl').open('x', encoding='utf-8', buffering=1)
    web_log = (run / 'web.log').open('xb')
    def event(kind, **fields):
        record = dict(event=kind, monotonic=time.monotonic(), **fields)
        try:
            log.write(json.dumps(record, ensure_ascii=False) + '\n')
        except OSError as exc:
            print('会话日志写入失败：' + str(exc), file=sys.stderr, flush=True)
        print(terminal_message(kind, fields), flush=True)
    child = None
    health_thread = None
    health_stop = threading.Event()
    health = {'stamp': time.monotonic(), 'error': None}
    stopped = []
    owned_launches = {}
    launch_logs = set()
    release_reported = set()
    app_control_logs = {}
    app_control_reported = set()
    failed = False
    ready = False
    probe_failures = 0
    def health_loop():
        while not health_stop.is_set():
            try:
                if shutil.disk_usage(ROOT / 'runs').free < 5 * 1024 ** 3:
                    raise RuntimeError('剩余空间低于 5 GiB，停止本次 stack 并保留录包')
                if isinstance(ops, BoardOps60120):
                    ops.check_session(os.getpid(), descendant)
                else:
                    check_conflicts(ops.snapshot(), os.getpid())
            except Exception as exc:
                health['error'] = str(exc)
                return
            health['stamp'] = time.monotonic()
            health_stop.wait(.5)
    try:
        old_lock = recover_stale_launch_lock(ROOT)
        if old_lock is not None:
            (run / 'stale_launch_lock.txt').write_text(old_lock)
            event('STALE_LOCK_RECOVERED')
        event('PREPARE_BEGIN', run=str(run))
        stopped = ops.prepare_session(lambda: STOP) if isinstance(ops, BoardOps60120) else prepare(ops, cancelled=lambda: STOP)
        event('VENDOR_STOPPED', components=stopped)
        if stopped:
            print('已停止板端冲突模块：' + ', '.join(stopped) + '（保留：robot-forward, robot-meb）', flush=True)
        else:
            print('板端无冲突模块需要停止（保留：robot-forward, robot-meb）', flush=True)
        if STOP:
            raise RuntimeError('用户取消')
        env = os.environ.copy()
        env.update(WGANAVI_EXCLUSIVE_CHECKED='1', WGANAVI_SUPERVISOR_PID=str(os.getpid()),
                   WGANAVI_SUPERVISOR_HEARTBEAT=str(heartbeat), WGANAVI_SUPERVISOR_STACKS=str(manifest), GO2_WS=str(ROOT))
        write_heartbeat(time.monotonic())
        bag = os.environ.get('WGANAVI_BAG', 'light')
        if bag not in ('light', 'diagnostic'):
            raise RuntimeError('录包模式无效')
        self_width = os.environ.get('WGANAVI_SELF_FILTER_WIDTH', '0.0')
        if self_width not in ('0.0', '0.6'):
            raise RuntimeError('自体过滤宽度无效')
        if self_width == '0.6':
            print('C60120：自体点云过滤总宽度 0.6 米，请留意近身障碍。', flush=True)
        cmd = [str(web_executable), '--ros-args', '-p', 'host:=0.0.0.0',
               '-p', 'port:=10086', '-p', 'workspace:=' + str(ROOT),
               '-p', 'direct_control:=true',
               '-p', 'web_dir:=' + str(ROOT / 'src/go2_web/web'),
               '-p', 'launch_cmd:=ros2 launch go2_bringup wganavi.launch.py candidate_extrinsics:=true enable_hardware:=true prepare_general_mode:=true bag:=' + bag + ' self_filter_width_m:=' + self_width]
        if args.probe_only:
            cmd = [str(sdk_executable), '--ros-args',
                   '-p', 'enable_hardware:=true', '-p', 'stationary_probe_s:=5.0']
            if args.prepare_general_mode:
                cmd += ['-p', 'prepare_general_mode:=true']
                event('MODE_SWITCH_REQUESTED', mode='general', warning='可能调整机身姿态，平移命令保持为零')
        parent = os.getpid()
        child = subprocess.Popen(cmd, cwd=ROOT, env=env, stdout=web_log, stderr=subprocess.STDOUT,
                                 start_new_session=True, preexec_fn=lambda: child_parent_death(parent))
        event('WEB_START', pid=child.pid)
        health_thread = threading.Thread(target=health_loop, name='exclusive-health', daemon=True)
        health_thread.start()
        started = time.monotonic()
        next_probe = started
        direct = DirectStart(event=event)
        page_ready = False
        while not STOP:
            now = time.monotonic()
            write_heartbeat(now)
            if child.poll() is not None:
                if args.probe_only and child.returncode == 0:
                    event('STATIONARY_PROBE_DONE')
                    break
                raise RuntimeError('工作进程提前退出：' + str(child.returncode))
            if args.probe_only and now - started > 40:
                raise RuntimeError('零速 SDK 验证超过 40 秒')
            if health['error']:
                raise RuntimeError(health['error'])
            if now - health['stamp'] > 25:
                raise RuntimeError('独占控制检查超过 25 秒未更新')
            if not args.probe_only and now >= next_probe:
                try:
                    state = api('/api/state', timeout=.4)
                    stack_state = state.get('stack') or {}
                    stack_log = stack_state.get('log')
                    if stack_log:
                        path = Path(stack_log).resolve()
                        if path.parent == (ROOT / 'runs' / '_web').resolve():
                            launch_logs.add(path)
                            log_state = app_control_logs.setdefault(path, {})
                            if path not in app_control_reported and app_control_log_update(path, log_state):
                                app_control_reported.add(path)
                                event('APP_CONTROL_BLOCKED')
                    if stack_state.get('release_warning') and stack_log not in release_reported:
                        release_reported.add(stack_log)
                        event('SDK_RELEASE_UNCONFIRMED', reason='连接是否断开将另行核查')
                    stack_pid = stack_state.get('pid', 0)
                    if stack_pid and stack_pid not in owned_launches:
                        if not descendant(stack_pid, os.getpid()):
                            raise RuntimeError('Web stack 进程不属于本次会话')
                        pgid, ticks = process_identity(stack_pid)
                        if pgid != stack_pid:
                            raise RuntimeError('Web stack 未使用独立进程组')
                        owned_launches[stack_pid] = ticks
                        event('STACK_GROUP_OWNED', pid=stack_pid, start_ticks=ticks)
                    if (state.get('stack') or {}).get('state') == 'failed':
                        raise RuntimeError('本次 stack 已失败退出，详见 launch 日志')
                    if not page_ready:
                        event('WEB_READY', url='http://127.0.0.1:10086')
                        page_ready = True
                    running_ready = direct.update(state)
                    probe_failures = 0
                    if running_ready and not ready:
                        event('READY', url='http://127.0.0.1:10086', warning=('手动驾驶没有自动避障。' if (state.get('stack') or {}).get('enable_motion') else '本次未开启运动。'))
                        ready = True
                except Exception as exc:
                    probe_failures += 1
                    if ready and probe_failures >= 3:
                        raise RuntimeError('Web/stack 连续三次健康检查失败：' + str(exc))
                    if not page_ready and now - started > 30:
                        raise RuntimeError('Web 未在 30 秒内就绪，见 web.log')
                    if page_ready and not ready and direct.started is not None and now - direct.started > 60:
                        raise RuntimeError('导航启动超时：' + str(exc))
                next_probe = now + 2
            time.sleep(.1)
    except Exception as exc:
        failed = True
        event('SESSION_ERROR', reason=str(exc))
    finally:
        # Normal Ctrl+C keeps the lease fresh while SIGINT drives SDK's normal
        # stop/release path. Faults revoke first, independent of blocked HTTP.
        shutdown_beats_stop = threading.Event()
        shutdown_beats = None
        if failed:
            try:
                write_heartbeat(0)
            except OSError as exc:
                event('LEASE_REVOKE_WRITE_FAILED', reason=str(exc))
        else:
            def finish_heartbeats():
                while not shutdown_beats_stop.is_set():
                    try:
                        write_heartbeat(time.monotonic())
                    except OSError as exc:
                        event('SHUTDOWN_HEARTBEAT_FAILED', reason=str(exc))
                        return
                    shutdown_beats_stop.wait(.1)
            shutdown_beats = threading.Thread(target=finish_heartbeats, daemon=True)
            shutdown_beats.start()
        if child is not None:
            if not args.probe_only:
                try:
                    api('/api/stack/stop', {})
                except Exception as exc:
                    event('STACK_STOP_API_UNAVAILABLE', reason=str(exc))
            code = stop_web(child, event)
            event('WEB_EXIT', pid=child.pid, code=code)
            if code not in (0, -signal.SIGINT):
                failed = True
        try:
            for row in manifest.read_text().splitlines():
                item = json.loads(row)
                if item['supervisor'] != os.getpid():
                    raise RuntimeError('stack ownership manifest invalid')
                owned_launches[item['pid']] = item['start_ticks']
        except Exception as exc:
            failed = True
            event('MANIFEST_READ_FAILED', reason=str(exc))
        for pgid, ticks in owned_launches.items():
            try:
                if not stop_owned_launch(pgid, ticks, event):
                    failed = True
                    event('STACK_GROUP_REMAINS', pgid=pgid)
            except Exception as exc:
                failed = True
                event('STACK_CLEANUP_FAILED', pgid=pgid, reason=str(exc))
        shutdown_beats_stop.set()
        if shutdown_beats:
            shutdown_beats.join(timeout=2)
            if shutdown_beats.is_alive():
                failed = True
                event('HEARTBEAT_THREAD_EXIT_TIMEOUT')
        try:
            write_heartbeat(0)
        except OSError as exc:
            failed = True
            event('LEASE_REVOKE_WRITE_FAILED', reason=str(exc))
        health_stop.set()
        if health_thread:
            health_thread.join(timeout=25)
            if health_thread.is_alive():
                failed = True
                event('HEALTH_THREAD_EXIT_TIMEOUT')
        for path in launch_logs:
            try:
                with path.open('rb') as stream:
                    stream.seek(0, os.SEEK_END)
                    stream.seek(max(0, stream.tell() - 256 * 1024))
                    unconfirmed = b'Release ACK/state not confirmed' in stream.read()
                if unconfirmed:
                    failed = True
                    if str(path) not in release_reported:
                        event('SDK_RELEASE_UNCONFIRMED', reason='释放回调缺失或状态未确认')
            except OSError as exc:
                failed = True
                event('FINAL_CHECK_FAILED', reason='无法读取本次控制日志: ' + str(exc))
        # Verify SDK connection was actually released; never reconnect to "test".
        if stopped or isinstance(ops, BoardOps60120):
            try:
                state = ops.snapshot()
                if state.get('sdk_connections', len(state['sdk_connection_pids'])):
                    failed = True
                    event('SDK_CONNECTION_REMAINS', pids=state['sdk_connection_pids'])
            except Exception as exc:
                failed = True
                event('FINAL_CHECK_FAILED', reason=str(exc))
        event('SESSION_END', failed=failed, vendor_components_stopped=stopped,
              vendor_auto_restart=False)
        web_log.close(); log.close()
        for stream in locks:
            stream.close()
    return 1 if failed else 0


if __name__ == '__main__':
    try:
        sys.exit(main())
    except Exception as exc:
        print('Web 启动失败：' + str(exc), file=sys.stderr)
        sys.exit(1)
