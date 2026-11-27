"""C60120 robot-launch preflight and ownership monitoring."""
import os
import re
import subprocess
import time
from pathlib import Path
import yaml
from control_preflight import sdk_connections

EXPECTED_MACHINE = '5dbfb12414a3456d9014d88183e338b1'
ANSI = re.compile(r'\x1b\[[0-9;]*[mK]')

def _egg(name):
    result = subprocess.run(['robot-launch', 'egg', name], capture_output=True, text=True, timeout=6, check=True)
    text = ANSI.sub('', result.stdout)
    match = re.search(r'^\s*status\s+(running|stopped)\s*$', text, re.M)
    if not match:
        raise RuntimeError('无法确认厂家进程状态: ' + name)
    return match.group(1)

def _topic(name):
    result = subprocess.run(['ros2', 'topic', 'echo', '--once', name], capture_output=True, text=True, timeout=10, check=True)
    return yaml.safe_load(result.stdout.split('---', 1)[0])

def _owners():
    owners=[]
    for line in sdk_connections():
        matches = {int(p) for p in re.findall(r'\bpid=(\d+)', line)}
        if len(matches) != 1:
            raise RuntimeError('无法核对 SDK 连接进程')
        owners.append(matches.pop())
    return owners

MOTION_SERVICE = 'robot_msys_motion.service'
MOTION_EXE = '/opt/robot_msys/robot_motion/bin/robot_msys_motion'

AUX_SERVICES = {
    'robot_msys_taskflow.service': '/opt/robot_msys/services/robot_taskflow/robot_taskflow.py',
    'robot_msys_navbridge.service': '/opt/robot_msys/services/robot_navbridge/robot_navbridge.py',
}

# Heavy non-navigation services (e.g. C40386 fire/meter/ir/nav3d) that starve LiDAR/SLAM CPU if left running.
# Note: keep unit names without .service suffix where sudoers rules match exact unit names.
EXTRA_STOP_SERVICES = (
    'fire-onnx-calibration',
    'fire-roi-calibration',
    'yibiao-meter',
    'robot_msys_nav3d',
    'robot_msys_ir',
    'robot_msys_vision',
    'robot_msys_media',
    'robot_msys_relay',
    'robot_msys_meter',
    'robot_msys_autocharge',
    'robot_msys_gw',
    'robot_msys_grenade',
)
EXTRA_STOP_EGGS = ('perception-seg', 'perception-track', 'image-decoder')

def _systemd_service(unit, script=None):
    result = subprocess.run(['systemctl', 'show', unit, '--property=LoadState',
                             '--property=ActiveState', '--property=MainPID'],
                            capture_output=True, text=True, timeout=6, check=True)
    fields = dict(line.split('=', 1) for line in result.stdout.splitlines() if '=' in line)
    load = fields.get('LoadState')
    state = fields.get('ActiveState')
    pid_text = fields.get('MainPID', '')
    if load == 'not-found' and state == 'inactive':
        return {'state': 'absent', 'pid': 0}
    if load != 'loaded' or state not in ('active', 'inactive') or not pid_text.isdigit():
        raise RuntimeError('无法确认厂家运动服务状态')
    pid = int(pid_text)
    if state == 'active':
        try:
            exe = os.readlink('/proc/%d/exe' % pid)
        except OSError as exc:
            raise RuntimeError('无法核实厂家运动服务身份') from exc
        if script is None:
            valid = exe == MOTION_EXE
        else:
            try:
                args = Path('/proc/%d/cmdline' % pid).read_bytes().split(b'\0')
                valid = Path(exe).name.startswith('python3') and len(args) > 1 and os.fsdecode(args[1]) == script
            except OSError:
                valid = False
        if pid <= 1 or not valid:
            raise RuntimeError('厂家服务进程身份不匹配: ' + unit)
    elif pid != 0:
        raise RuntimeError('厂家运动服务状态与进程不一致')
    return {'state': state, 'pid': pid}

def _motion_service():
    return _systemd_service(MOTION_SERVICE)

def _aux_services():
    return {unit: _systemd_service(unit, script) for unit, script in AUX_SERVICES.items()}

def _extra_stop_services():
    active = []
    for unit in EXTRA_STOP_SERVICES:
        result = subprocess.run(['systemctl', 'is-active', unit], capture_output=True, text=True, timeout=6)
        if result.stdout.strip() == 'active':
            active.append(unit)
    return active

class BoardOps60120:
    def __init__(self):
        if Path('/etc/machine-id').read_text().strip() != EXPECTED_MACHINE:
            raise RuntimeError('板卡身份与 C60120 不匹配')
    def snapshot(self):
        return {'algorithm': _egg('robot-alg-manager'), 'nav': _egg('nav'),
                'robot_slam': _egg('robot_slam'), 'localization': _egg('localization'),
                'forward': _egg('robot-forward'), 'meb': _egg('robot-meb'),
                'motion': _motion_service(), 'aux': _aux_services(), 'sdk_connection_pids': _owners()}
    def prepare_session(self, cancelled):
        state = self.snapshot()
        if state['forward'] != 'running' or state['meb'] != 'running':
            raise RuntimeError('厂家转发或 MEB 未运行，拒绝启动')
        expected = {state['motion']['pid']} if state['motion']['state'] == 'active' else set()
        if len(state['sdk_connection_pids']) > 1 or any(pid not in expected for pid in state['sdk_connection_pids']):
            raise RuntimeError('板上已有未识别的 SDK 控制连接')
        if state['nav'] == 'running':
            nav = _topic('/navigation_state')
            if nav.get('state') != 0 or nav.get('function_id') != 0:
                raise RuntimeError('厂家导航不在待机状态')
        if state['robot_slam'] == 'running':
            arc = _topic('/arc_mapping_state')
            if (arc.get('data') or {}).get('data') != 1:
                raise RuntimeError('厂家建图状态不是当前确认过的就绪候选值')
        stopped=[]
        for unit, old in state['aux'].items():
            if old['state'] != 'active': continue
            if cancelled(): raise RuntimeError('用户取消；已停止: ' + ', '.join(stopped))
            if _systemd_service(unit, AUX_SERVICES[unit]) != old:
                raise RuntimeError('厂家服务身份发生变化: ' + unit)
            result = subprocess.run(['sudo', '-n', 'systemctl', 'stop', unit], capture_output=True, text=True, timeout=20)
            if result.returncode:
                raise RuntimeError('停止厂家服务失败: ' + unit + '；已停止: ' + ', '.join(stopped))
            stopped.append(unit)
            if _systemd_service(unit, AUX_SERVICES[unit])['state'] != 'inactive':
                raise RuntimeError('厂家服务未确认停止: ' + unit)
        for key, egg_name, label in (('nav', 'nav', '厂家导航'), ('robot_slam', 'robot_slam', '厂家建图'),
                                     ('localization', 'localization', '厂家定位'), ('algorithm', 'robot-alg-manager', '厂家导航管理器')):
            if state[key] != 'running':
                continue
            if cancelled(): raise RuntimeError('用户取消；已停止: ' + ', '.join(stopped))
            result = subprocess.run(['robot-launch', 'stop', egg_name], capture_output=True, text=True, timeout=20)
            if result.returncode:
                raise RuntimeError(f'停止{label}失败: ' + result.stderr.strip())
            deadline = time.monotonic() + 15
            while time.monotonic() < deadline:
                if _egg(egg_name) == 'stopped': break
                time.sleep(.3)
            else: raise RuntimeError(f'{label}未确认停止')
            stopped.append(egg_name)
        if cancelled(): raise RuntimeError('用户取消；已停止: ' + ', '.join(stopped))
        if state['motion']['state'] == 'active':
            current = _motion_service()
            if current != state['motion']:
                raise RuntimeError('厂家运动服务身份发生变化；已停止: ' + ', '.join(stopped))
            result = subprocess.run(['sudo', '-n', 'systemctl', 'stop', MOTION_SERVICE],
                                    capture_output=True, text=True, timeout=20)
            if result.returncode:
                raise RuntimeError('停止厂家运动服务失败；已停止: ' + ', '.join(stopped) + '；' + result.stderr.strip())
            stopped.append(MOTION_SERVICE)
            deadline = time.monotonic() + 12
            while time.monotonic() < deadline:
                if _motion_service()['state'] in ('inactive', 'absent') and not _owners(): break
                time.sleep(.3)
            else: raise RuntimeError('厂家运动服务或 SDK 连接未退出；已停止: ' + ', '.join(stopped))
        for unit in _extra_stop_services():
            if cancelled(): raise RuntimeError('用户取消；已停止: ' + ', '.join(stopped))
            result = subprocess.run(['sudo', '-n', '/usr/bin/systemctl', 'stop', unit], capture_output=True, text=True, timeout=20)
            if result.returncode == 0:
                stopped.append(unit)
        for egg_name in EXTRA_STOP_EGGS:
            try:
                if _egg(egg_name) != 'running':
                    continue
            except Exception:
                continue
            if cancelled(): raise RuntimeError('用户取消；已停止: ' + ', '.join(stopped))
            result = subprocess.run(['robot-launch', 'stop', egg_name], capture_output=True, text=True, timeout=20)
            if result.returncode == 0:
                stopped.append(egg_name)
        self.check_session(os.getpid(), lambda p, a: False)
        return stopped
    def check_session(self, supervisor, descendant):
        state=self.snapshot()
        if (state['algorithm'] != 'stopped' or state['nav'] != 'stopped' or
                state['robot_slam'] != 'stopped' or state['localization'] != 'stopped' or
                state['forward'] != 'running' or state['meb'] != 'running'):
            raise RuntimeError('厂家导航恢复或转发/MEB 状态发生变化')
        if any(service['state'] not in ('inactive', 'absent') for service in state['aux'].values()):
            raise RuntimeError('厂家任务或导航桥服务重新启动')
        if state['motion']['state'] not in ('inactive', 'absent'):
            raise RuntimeError('厂家运动服务重新启动')
        if len(state['sdk_connection_pids']) > 1 or any(not descendant(pid, supervisor) for pid in state['sdk_connection_pids']):
            raise RuntimeError('发现非本会话 SDK 连接')
        return state
