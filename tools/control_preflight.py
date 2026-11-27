#!/usr/bin/env python3
"""Read-only assessment of control conflicts; never sends motion or stops services."""
import json, os, re, subprocess, sys, urllib.request
from pathlib import Path

API = 'http://127.0.0.1:8778'
SDK_PEER = '192.168.168.168:8081'
BRIDGE = Path('/home/robot/navigation/3D_nav/current/install/nav2_cmd_mqtt_json_bridge/lib/nav2_cmd_mqtt_json_bridge/cmd_vel_mqtt_json_bridge')

def get_json(path, timeout=3):
    with urllib.request.urlopen(API+path, timeout=timeout) as r:
        return json.load(r)

def sdk_connections():
    p=subprocess.run(['ss','-Htnp','state','established'],capture_output=True,text=True,timeout=4,check=True)
    return [line for line in p.stdout.splitlines() if re.search(r'\b'+re.escape(SDK_PEER)+r'(?:\s|$)',line)]

def exact_bridge_pids():
    if not BRIDGE.exists():
        raise RuntimeError('厂家桥接程序路径不存在，无法核对身份')
    expected=str(BRIDGE.resolve());found=[]
    for p in Path('/proc').iterdir():
        if not p.name.isdigit(): continue
        try:
            if p.stat().st_uid == os.getuid() and os.readlink(p/'exe') == expected:
                found.append(int(p.name))
        except (FileNotFoundError,ProcessLookupError,PermissionError,OSError):
            continue
    return sorted(found)

def collect():
    mapping=get_json('/api/mapping/progress')
    procs=get_json('/api/procs')
    teleop=get_json('/api/teleop')
    if not isinstance(mapping.get('active'),bool) or not isinstance(teleop.get('enabled'),bool):
        raise RuntimeError('厂家建图或遥控状态不完整')
    svc=subprocess.run(['systemctl','is-active','robot_msys_motion.service'],capture_output=True,text=True,timeout=4)
    if svc.returncode not in (0,3): raise RuntimeError('无法确认底盘服务状态')
    main=subprocess.run(['systemctl','show','--property=MainPID','--value','robot_msys_motion.service'],capture_output=True,text=True,timeout=4,check=True)
    if not main.stdout.strip().isdigit(): raise RuntimeError('无法确认底盘服务进程身份')
    main_pid=int(main.stdout.strip())
    connections=sdk_connections()
    owners=[]
    for line in connections:
        pids={int(pid) for pid in re.findall(r'\bpid=(\d+)',line)}
        if len(pids)!=1: raise RuntimeError('无法确认 SDK 连接归属')
        owners.append(pids.pop())
    pmap={p['id']:p.get('running') for p in procs['procs']}
    if not all(k in pmap and isinstance(pmap[k],bool) for k in ('tracker','orchestrator','mapping','mapping_pgo')):
        raise RuntimeError('厂家进程状态不完整')
    result={'mapping_active':mapping['active'],'mapping_process':pmap['mapping'],
            'mapping_pgo_process':pmap['mapping_pgo'],'vendor_teleop_enabled':teleop['enabled'],
            'tracker_running':pmap['tracker'],'orchestrator_running':pmap['orchestrator'],
            'motion_service':svc.stdout.strip(),'bridge_pids':exact_bridge_pids(),
            'sdk_connections':len(connections),'sdk_connection_pids':owners,'motion_main_pid':main_pid,
            'exclusive_control_ready':False}
    # No claim about robot's actual APP ownership or control-server status from
    # network and ROS discovery alone. Those require an authorized session.
    return result

def main():
    result=collect()
    result['next']='仅只读检查，尚未接管或停止任何服务；需要完整互斥与退出验证。'
    print(json.dumps(result,ensure_ascii=False,indent=2))
    return 0

if __name__=='__main__':
    try:sys.exit(main())
    except Exception as exc:
        print('控制预检失败：'+str(exc),file=sys.stderr);sys.exit(1)
