#!/usr/bin/env python3
"""Board-only keyboard SDK session; prepared for staged integration tests.

A real run stops the explicitly authorized vendor tracker, orchestrator, bridge
and motion service. It never sends signals by process-name patterns. The worker
owns the SDK session and handles stop/release. This entry is not yet connected
to board_up; it must not be used for robot motion before on-site validation.
"""
import argparse, fcntl, json, math, os, signal, subprocess, sys, tempfile, threading, time
from pathlib import Path
from control_board import BoardOps
from control_transition import prepare

ROOT=Path(__file__).resolve().parent.parent
STOP=False

def on_signal(signum,frame):
    global STOP
    STOP=True

def ensure_quiet_node():
    import rclpy
    from rclpy.node import Node
    from rclpy.qos import qos_profile_sensor_data
    from rclpy.signals import SignalHandlerOptions
    from geometry_msgs.msg import Twist
    rclpy.init(args=[],signal_handler_options=SignalHandlerOptions.NO)
    class Monitor(Node):
        def __init__(self):
            super().__init__('wganavi_control_monitor')
            self.conflict=False
            self.sub=self.create_subscription(Twist,'/cmd_vel',self.receive,qos_profile_sensor_data)
        def receive(self,m):
            values=(m.linear.x,m.linear.y,m.linear.z,m.angular.x,m.angular.y,m.angular.z)
            if not all(math.isfinite(v) and abs(v)<1e-5 for v in values):self.conflict=True
    return rclpy,Monitor()

def wait_quiet(rclpy,node,seconds,deadline):
    start=time.monotonic()
    while not STOP and time.monotonic()-start<seconds:
        if time.monotonic()>deadline: raise RuntimeError('等待外部速度话题安静超时')
        rclpy.spin_once(node,timeout_sec=.05)
        if node.conflict:raise RuntimeError('发现其他速度命令，拒绝启动或结束本次控制')
    if STOP:raise RuntimeError('用户已取消')

def main():
    global STOP
    parser=argparse.ArgumentParser()
    parser.add_argument('--dry-run',action='store_true',help='只检查，不停止服务或连接 SDK')
    args=parser.parse_args()
    ops=BoardOps()
    if args.dry_run:
        print(json.dumps(ops.snapshot(),ensure_ascii=False,indent=2));return 0
    if not sys.stdin.isatty():raise RuntimeError('真实控制必须在可交互终端中启动')
    binary=ROOT/'runs/sdk_build/sdk_keyboard'
    if not binary.is_file() or not os.access(binary,os.X_OK):raise RuntimeError('SDK 键盘程序不存在')
    if os.getuid()==0:raise RuntimeError('请用 robot 用户运行，不要使用 root')
    lock=open(Path(tempfile.gettempdir())/('wganavi-control-'+str(os.getuid())+'.lock'),'a+')
    try:fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
    except BlockingIOError:raise RuntimeError('已有 v5 控制会话')
    for sig in (signal.SIGINT,signal.SIGTERM,signal.SIGHUP):signal.signal(sig,on_signal)
    rclpy=None;node=None;worker=None;stopped=[];check_thread=None;stop_check=threading.Event()
    cleanup_error=None
    state={'stamp':time.monotonic(),'error':None}
    run=Path(tempfile.mkdtemp(prefix='keyboard_',dir=str(ROOT/'runs')))
    log=(run/'session.jsonl').open('x',encoding='utf-8',buffering=1)
    def event(kind,**fields):
        log.write(json.dumps(dict(event=kind,**fields),ensure_ascii=False)+'\n')
        print('[控制]',kind,fields,flush=True)
    def health_loop():
        while not stop_check.is_set():
            try:
                s=ops.snapshot()
                if (s['mapping_active'] or s['mapping_process'] or s['mapping_pgo_process'] or
                    s['vendor_teleop_enabled'] or s['tracker_running'] or s['orchestrator_running'] or
                    s['motion_service']!='inactive' or s['bridge_pids'] or s['sdk_connections']>1 or
                    any(pid!=worker.pid for pid in s['sdk_connection_pids'])):
                    state['error']='检测到其他控制源恢复或存在额外 SDK 连接'
            except Exception as exc:state['error']='互斥检查失败：'+str(exc)
            state['stamp']=time.monotonic()
            if state['error']:return
            stop_check.wait(1.)
    try:
        rclpy,node=ensure_quiet_node()
        event('PREPARE_BEGIN')
        stopped=prepare(ops, cancelled=lambda: STOP)
        event('OLD_SOURCES_STOPPED',components=stopped)
        wait_quiet(rclpy,node,2.,time.monotonic()+5.)
        if STOP:raise RuntimeError('用户已取消')
        env=os.environ.copy();env['WGANAVI_EXCLUSIVE_CHECKED']='1'
        # Worker stays in this terminal's foreground process group so keys and
        # SIGINT reach it. It additionally uses PR_SET_PDEATHSIG.
        worker=subprocess.Popen([str(binary),'--supervised'],env=env)
        event('WORKER_START',pid=worker.pid)
        check_thread=threading.Thread(target=health_loop,name='control-health',daemon=True);check_thread.start()
        while not STOP and worker.poll() is None:
            rclpy.spin_once(node,timeout_sec=.05)
            if node.conflict:raise RuntimeError('检测到其他 /cmd_vel 非零命令')
            if state['error']:raise RuntimeError(state['error'])
            if time.monotonic()-state['stamp']>6:raise RuntimeError('互斥监测超时')
        if worker.poll() is not None and worker.returncode!=0:
            raise RuntimeError('SDK 工作进程退出，返回码 '+str(worker.returncode))
        event('SESSION_STOP_REQUEST')
    except Exception as exc:
        event('SESSION_ERROR',reason=str(exc))
        raise
    finally:
        stop_check.set()
        if worker is not None and worker.poll() is None:
            worker.send_signal(signal.SIGINT)
            try:worker.wait(timeout=8)
            except subprocess.TimeoutExpired:
                event('WORKER_INTERRUPT_TIMEOUT')
                worker.terminate()
                try:worker.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    event('WORKER_TERMINATE_TIMEOUT');worker.kill();worker.wait(timeout=3)
        if worker is not None:
            event('WORKER_EXIT',pid=worker.pid,code=worker.returncode)
            if worker.returncode not in (0,None):
                print('SDK 退出非零；不能确认停速或控制权释放，请检查遥控器及会话记录。',file=sys.stderr)
                cleanup_error='SDK 工作进程未能确认正常退出'
        if check_thread is not None:check_thread.join(timeout=8)
        if check_thread is not None and check_thread.is_alive():
            cleanup_error='互斥监测线程未能退出'
        if node is not None:node.destroy_node()
        if rclpy is not None and rclpy.ok():rclpy.shutdown()
        event('SESSION_END',vendor_components_stopped=stopped)
        log.close();lock.close()
    if cleanup_error:raise RuntimeError(cleanup_error)
    return 0

if __name__=='__main__':
    try:sys.exit(main())
    except Exception as exc:print('控制会话失败：'+str(exc),file=sys.stderr);sys.exit(1)
