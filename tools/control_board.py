"""Explicit board-only control lifecycle actions; never invoked by import."""
import json, os, select, signal, subprocess, time, urllib.request
from pathlib import Path
import control_preflight

class BoardOps:
    def snapshot(self):
        return control_preflight.collect()

    def stop_managed(self, ident):
        if ident not in ('orchestrator','tracker'):
            raise ValueError('unsupported managed component')
        req=urllib.request.Request(control_preflight.API+'/api/proc/stop',
             data=json.dumps({'id':ident}).encode(),headers={'Content-Type':'application/json'},method='POST')
        with urllib.request.urlopen(req,timeout=8) as r:
            body=json.load(r)
        if not body.get('ok',False):
            raise RuntimeError('厂家管理器拒绝停止 '+ident+': '+str(body))
        deadline=time.monotonic()+10
        while time.monotonic()<deadline:
            state={p['id']:p.get('running') for p in control_preflight.get_json('/api/procs')['procs']}
            if state.get(ident) is False:return
            time.sleep(.2)
        raise RuntimeError('厂家管理器未确认停止 '+ident)

    def stop_verified_bridge(self,pid):
        expected=str(control_preflight.BRIDGE.resolve())
        # pidfd pins the process identity. Confirm executable and UID again
        # after opening; never send a signal based on a process name/pattern.
        fd=os.pidfd_open(int(pid),0)
        try:
            proc=Path('/proc')/str(pid)
            if proc.stat().st_uid!=os.getuid() or os.readlink(proc/'exe')!=expected:
                raise RuntimeError('桥接进程身份已变化')
            signal.pidfd_send_signal(fd,signal.SIGTERM)
            poll=select.poll();poll.register(fd,select.POLLIN)
            if not poll.poll(5000):
                raise RuntimeError('桥接进程未在 5 秒内正常退出')
        finally:
            os.close(fd)

    def stop_motion_service(self):
        subprocess.run(['sudo','-n','systemctl','stop','robot_msys_motion.service'],timeout=12,check=True)
        deadline=time.monotonic()+8
        while time.monotonic()<deadline:
            p=subprocess.run(['systemctl','is-active','robot_msys_motion.service'],capture_output=True,text=True,timeout=3)
            if p.returncode==3 and p.stdout.strip()=='inactive':return
            time.sleep(.2)
        raise RuntimeError('底盘服务没有确认停止')

    def verify_quiet(self):
        deadline=time.monotonic()+10
        state=None
        while time.monotonic()<deadline:
            state=self.snapshot()
            if (not state['mapping_active'] and not state['mapping_process'] and not state['mapping_pgo_process']
                and not state['vendor_teleop_enabled'] and not state['tracker_running'] and not state['orchestrator_running']
                and state['motion_service']=='inactive' and not state['bridge_pids'] and state['sdk_connections']==0):
                return
            time.sleep(.3)
        raise RuntimeError('旧控制源或 SDK 连接仍存在：'+json.dumps(state,ensure_ascii=False))
