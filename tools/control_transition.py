"""Control takeover state transitions. Platform actions are injected and testable."""

class TakeoverError(RuntimeError):
    pass


def prepare(ops, cancelled=lambda: False):
    """Stop authorized high-level competitors, then verify all required states.

    On failure after stopping something, never launch an SDK worker or restart
    the old navigation automatically: it could resume a prior goal. The caller
    must report exactly what was stopped and how to recover it.
    """
    state=ops.snapshot()
    if state['mapping_active'] or state['mapping_process'] or state['mapping_pgo_process']:
        raise TakeoverError('厂家建图仍在运行；先保存并结束建图')
    if state['vendor_teleop_enabled']:
        raise TakeoverError('厂家网页遥控仍启用')
    expected=1 if state['motion_service']=='active' else 0
    expected_owners={state['motion_main_pid']} if expected and state['motion_main_pid'] else set()
    if state['sdk_connections'] > expected or any(pid not in expected_owners for pid in state['sdk_connection_pids']):
        raise TakeoverError('发现无法归属的 SDK 连接，拒绝接管')
    stopped=[]
    try:
        for name in ('orchestrator','tracker'):
            if cancelled(): raise TakeoverError('用户已取消')
            if state[name+'_running']:
                ops.stop_managed(name)
                stopped.append(name)
        for pid in state['bridge_pids']:
            if cancelled(): raise TakeoverError('用户已取消')
            ops.stop_verified_bridge(pid)
            stopped.append('bridge:'+str(pid))
        if cancelled(): raise TakeoverError('用户已取消')
        if state['motion_service']=='active':
            ops.stop_motion_service()
            stopped.append('motion_service')
        if cancelled(): raise TakeoverError('用户已取消')
        ops.verify_quiet()
    except Exception as exc:
        raise TakeoverError('接管中止；已停止的组件：'+(', '.join(stopped) or '无')+'；原因：'+str(exc)) from exc
    return stopped
