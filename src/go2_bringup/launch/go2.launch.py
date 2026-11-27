"""go2_v3 real-robot entry: mode:=check|map|nav|realtime.

check  start-up checks only, prints the report, starts nothing
map    dev_bridge + Leg-KILO + loc_pose + per_scan + mot_cmd_mux + safe_gate + bag (+ web_server); drive from the web console
       (or dev_teleop in a 2nd terminal)
nav    map + per_map + loc_align + loc_map_check + per_evidence + mot_recover + mot_nav (own planner + follower, C++)
       + task_executor
realtime  KILO + observed-only online map + unknown-blocking evidence + original navigation/task chain;
          map origin is the current KILO/odom origin, no pre-saved map or Gazebo input is used.

Arguments: enable_motion:=false (default; dev_bridge sends nothing to the dog), manual:=false (map mode only),
map:=<name> (maps/<name>/map.yaml), bag:=light|full|diagnostic|off, web:=true (the web console, http://web_host:web_port/, default
127.0.0.1:8080; normally the console starts this launch itself: `ros2 run go2_web web_server`), verbose:=false, offline:=false
(skip the network check, desk tests without the dog), iface:=eno1 (eth1 on the board),
mid360:=auto|off (map / nav: start the Livox driver first when it is not running, see go2_bringup/mid360_session.py),
slam:=kilo|liosam (which SLAM feeds /kilo_odom; default kilo = Leg-KILO. liosam = attaches to the board owner's already-running LIO-SAM outputs (never starts his nodes), behind
go2_loc/lio_bridge.py, same downstream stack; tools/board_up.sh liosam starts the web console with it).
Every check runs BEFORE any node starts: a launch that died half-way used to leave orphan nodes (old record, 2026-10-25).
"""
import math
import os
from pathlib import Path

import yaml
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import (DeclareLaunchArgument, ExecuteProcess, IncludeLaunchDescription, LogInfo, OpaqueFunction,
                            RegisterEventHandler, SetEnvironmentVariable, Shutdown)
from launch.event_handlers import OnProcessExit, OnShutdown
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node, SetRemap

from go2_bringup import mid360_session, run_dir, startup_check, lio_attachment
from go2_common import names as topic_names
from go2_common import geometry as geometry_mod
from go2_common import speeds as speeds_mod
from go2_common.events import RUN_DIR_ENV, append_event_line, format_event
from go2_common.names import EVENT_TOPICS, FRAME_BASE, FRAME_MID360
from go2_common.node import GEOMETRY_ENV

ARGS = {'mode': 'map', 'enable_motion': 'false', 'manual': 'false', 'map': 'my_map_merged', 'bag': 'light',
        'web': 'true', 'web_host': '127.0.0.1', 'web_port': '8080',
        'verbose': 'false', 'offline': 'false', 'iface': 'eno1', 'mid360': 'auto', 'slam': 'kilo'}


def _bool(context, name):
    value = context.launch_configurations[name].lower()
    if value not in ('true', 'false'):
        raise RuntimeError(f'{name}:={value} must be true or false (a typo used to be ignored silently)')
    return value == 'true'


def run_event(name, **fields):
    text = format_event('run', name, fields)
    append_event_line(text)
    return LogInfo(msg=text)


def stack(context):
    raise RuntimeError('旧宇树启动入口不适用于智元机器人；wganavi 真机启动链尚未完成')
    cfg = context.launch_configurations
    unknown = sorted(set(cfg) - set(ARGS))
    if unknown:
        raise RuntimeError(f'unknown launch arguments {unknown}; known: {sorted(ARGS)}')
    mode = cfg['mode']
    if mode not in ('check', 'map', 'nav', 'realtime'):
        raise RuntimeError(f'mode:={mode} must be check, map, nav or realtime')
    enable_motion, manual = _bool(context, 'enable_motion'), _bool(context, 'manual')
    verbose, offline = _bool(context, 'verbose'), _bool(context, 'offline')
    web = _bool(context, 'web')
    if manual and mode != 'map':
        raise RuntimeError('manual:=true is only allowed with mode:=map')
    if cfg['bag'] not in ('light', 'full', 'diagnostic', 'off'):
        raise RuntimeError(f'bag:={cfg["bag"]} must be light, full, diagnostic or off')
    if cfg['mid360'] not in ('auto', 'off'):
        raise RuntimeError(f'mid360:={cfg["mid360"]} must be auto or off')
    slam = cfg['slam']
    if slam not in ('kilo', 'liosam'):
        raise RuntimeError(f'slam:={slam} must be kilo or liosam')
    if mode == 'realtime' and slam != 'kilo':
        raise RuntimeError('realtime currently requires slam:=kilo; external LIO attachment remains map/nav only')
    publish_imu_enabled = slam != 'liosam'
    ws = startup_check.workspace_root()
    share = Path(get_package_share_directory('go2_bringup'))
    geometry_file = share / 'config' / 'geometry.yaml'
    map_dir = ws / 'maps' / cfg['map']
    if slam == 'kilo' and mode != 'check' and lio_attachment.process_configs(
            Path(mid360_session.LIVOX_ROOT)/'install/lio_sam/lib/lio_sam/lio_sam_mapOptimization'):
        raise RuntimeError('external LIO-SAM is already running; stop it with its owner controls before starting Leg-KILO, or use slam:=liosam')
    # Inspect before acquiring the lock or starting any node. Do not start a second mapper or alter the owner's inputs.
    attachment = lio_attachment.snapshot(None, mid360_session.LIVOX_ROOT, geometry_file) if slam == 'liosam' and mode != 'check' else None

    # ---- checks first; nothing has started yet ----
    results = startup_check.run_all(ws, 'nav' if mode == 'check' else mode, offline, cfg['iface'], map_dir, geometry_file)
    report = [LogInfo(msg=r.line()) for r in results]
    bad = startup_check.failures(results)
    if mode == 'check':
        return report + [LogInfo(msg=f'[run] CHECK {"PASS" if not bad else "FAIL"} failed={len(bad)} (mode:=check starts nothing)'),
                         Shutdown(reason='mode:=check done')]
    if bad:
        for r in results:
            print(r.line(), flush=True)
        raise RuntimeError('start-up checks failed: ' + '; '.join(f'{r.name}: {r.detail}' for r in bad))

    if web:                                    # a busy port would only kill web_server after everything else started
        import socket
        with socket.socket() as probe:
            probe.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            try:
                probe.bind((cfg['web_host'], int(cfg['web_port'])))
            except OSError as e:
                raise RuntimeError(f'web port {cfg["web_host"]}:{cfg["web_port"]} not available ({e}); use web_port:=... or web:=false')

    # ---- run directory, lock ----
    lock = ws / 'runs' / '.go2.lock'
    run_dir.acquire_lock(lock)
    run = run_dir.create(ws, mode, dict(cfg), geometry_file, cfg['map'] if mode == 'nav' else '')
    os.environ[RUN_DIR_ENV] = str(run)          # this launch process's own events
    run_dir.link_launch_log(run)
    started_s = run_dir.now_s()
    env = [SetEnvironmentVariable(RUN_DIR_ENV, str(run)), SetEnvironmentVariable(GEOMETRY_ENV, str(geometry_file)),
           SetEnvironmentVariable('ROS_LOG_DIR', str(run / 'ros_log')),
           SetEnvironmentVariable('RCUTILS_COLORIZED_OUTPUT', '0'),
           SetEnvironmentVariable(speeds_mod.SPEEDS_ENV, str(share / 'config' / 'speeds.yaml')),   # plain white terminal (user request 2026-10-25)
           SetEnvironmentVariable('GO2_MISSIONS_DIR', str(ws / 'missions'))]
    mid360_state = ('external LIO: driver left alone' if slam == 'liosam' else
                    mid360_session.ensure() if cfg['mid360'] == 'auto' else 'off')
    actions = env + report + [run_event('START', mode=mode, run=run.name, enable_motion=enable_motion, manual=manual, slam=slam,
                                        publish_imu_enabled=publish_imu_enabled),
                              run_event('MID360_SESSION', state=mid360_state)]
    if slam == 'liosam':
        actions += [SetRemap(src='/tf', dst=topic_names.LOC_TF), SetRemap(src='/tf_static', dst=topic_names.LOC_TF_STATIC)]
    spd = speeds_mod.load(share / 'config' / 'speeds.yaml')
    ext_log = [] if verbose else ['--ros-args', '--log-level', 'warn']   # external nodes: WARN unless verbose (spec 8)

    # ---- L0 ----
    desc = Path(get_package_share_directory('go2_description'))
    mount = geometry_mod.load(geometry_file)
    urdf = (desc / 'urdf/go2_description.urdf').read_text().replace('package://go2_description/', desc.as_uri() + '/')
    actions += [
        Node(package='go2_dev', executable='dev_bridge', name='dev_bridge', output='screen', parameters=[{
            'network_interface': cfg['iface'], 'enable_motion': enable_motion,
            'publish_imu_enabled': publish_imu_enabled,
            'max_vy_mps': spd.manual_side_mps if manual else spd.side_mps, 'cmd_timeout_s': 0.9 if manual else 0.3}]),
        # the Livox Mid360 (driver + adapter are started on the board by mid360_session.py, not here): clouds stay in the lidar frame,
        # the lidar pose in `base` comes from geometry.yaml (the same numbers go into Leg-KILO's extrinsic, run_dir.write_kilo_config)
        Node(package='go2_dev', executable='dev_mid360', name='dev_mid360', output='screen'),
        Node(package='tf2_ros', executable='static_transform_publisher', name='mid360_static_tf', output='screen', arguments=[
            '--x', str(mount.mid360_x_m), '--y', str(mount.mid360_y_m), '--z', str(mount.mid360_z_m),
            '--roll', str(math.radians(mount.mid360_roll_deg)), '--pitch', str(math.radians(mount.mid360_pitch_deg)),
            '--yaw', str(math.radians(mount.mid360_yaw_deg)), '--frame-id', FRAME_BASE, '--child-frame-id', FRAME_MID360] + ext_log),
        # the leg-joint transforms (12 per message, 16 msgs/s) are not used by anything (RViz is gone, no node asks for a leg frame):
        # /tf -> /rsp_tf so no TF listener has to digest them; fixed joints still go to /tf_static
        Node(package='robot_state_publisher', executable='robot_state_publisher', output='screen',
             parameters=[{'robot_description': urdf}], arguments=ext_log + ['-r', '/tf:=/rsp_tf']),
    ]

    # ---- L1: the SLAM behind /kilo_odom (Leg-KILO, or LIO-SAM + lio_bridge), then loc_pose ----
    kilo_share = Path(get_package_share_directory('legkilo'))
    if slam == 'kilo':
        kilo_cfg = run_dir.write_kilo_config(run, kilo_share, geometry_file)
        actions.append(IncludeLaunchDescription(
            PythonLaunchDescriptionSource(str(kilo_share / 'launch' / 'kilo_go2.launch.py')),
            launch_arguments={'config_file': str(kilo_cfg), 'stderrthreshold': '0' if verbose else '1'}.items()))
    else:
        attachment_file = lio_attachment.save_snapshot(run, attachment)
        actions.append(Node(package='go2_loc', executable='lio_bridge', name='lio_bridge', output='screen',
                            sigterm_timeout='40', sigkill_timeout='5',  # export child has a 35 s budget; do not interrupt at launch's default 5 s
                            parameters=[{'attachment_file': str(attachment_file), 'mode': mode}]))
    # LIO-SAM answers at ~3-4 Hz with 0.4 s latency on this board (real run 2026-11-09), Leg-KILO at ~15 Hz: with the default 0.5 s
    # timeout loc_pose said LOST (kilo_stale) every few seconds just because two poses were > 0.5 s apart
    loc_params = [{'kilo_timeout_s': 1.5}] if slam == 'liosam' else []
    actions.append(Node(package='go2_loc', executable='loc_pose', name='loc_pose', output='screen', parameters=loc_params))

    # ---- L2-L4 ----
    actions += [
        Node(package='go2_per', executable='per_scan', name='per_scan', output='screen'),
        Node(package='go2_mot', executable='mot_cmd_mux', name='mot_cmd_mux', output='screen'),
        Node(package='go2_safe', executable='safe_gate', name='safe_gate', output='screen',
             parameters=[{'manual': manual, 'mode': 'nav' if mode == 'realtime' else mode}]),
    ]

    if mode in ('nav', 'realtime'):
        if mode == 'nav':
            map_yaml = str(map_dir / 'map.yaml')
            actions += [
            Node(package='go2_per', executable='per_map', name='per_map', output='screen',
                 parameters=[{'yaml_filename': map_yaml}]),
            Node(package='go2_loc', executable='loc_align', name='loc_align', output='screen'),
            Node(package='go2_loc', executable='loc_map_check', name='loc_map_check', output='screen'),
            ]
        else:
            actions += [
                # One stable map origin per launch; do not run loc_align in this mode.
                Node(package='tf2_ros', executable='static_transform_publisher', name='realtime_map_origin', output='screen',
                     arguments=['--x', '0', '--y', '0', '--z', '0', '--roll', '0', '--pitch', '0', '--yaw', '0',
                                '--frame-id', 'map', '--child-frame-id', 'odom'] + ext_log),
                Node(package='go2_per', executable='per_online_map', name='per_online_map', output='screen'),
                Node(package='go2_task', executable='task_realtime', name='task_realtime', output='screen',
                     parameters=[{'enable_motion': enable_motion}]),
            ]
        actions += [
            Node(package='go2_per', executable='per_evidence', name='per_evidence', output='screen',
                 parameters=[{'dynamic_ttl_s': 5.0, 'static_ttl_s': 90.0, 'static_min_s': 3.0}])
            if mode == 'nav' else
            Node(package='go2_per', executable='per_realtime_evidence', name='per_evidence', output='screen',
                 parameters=[{'dynamic_ttl_s': 5.0, 'static_ttl_s': 90.0, 'static_min_s': 3.0}]),
            Node(package='go2_mot', executable='mot_recover', name='mot_recover', output='screen'),
            Node(package='go2_task', executable='task_executor', name='task_executor', output='screen',
                 parameters=[{'missions_dir': str(ws / 'missions'), 'require_alignment': mode != 'realtime'}]),
        ]
        # own planner + follower (C++, go2_nav): geometry and speeds come from the two files, nothing is typed twice
        actions.append(Node(package='go2_nav', executable='mot_nav', name='mot_nav', output='screen',
                            parameters=[{'geometry_file': str(geometry_file), 'speeds_file': str(share / 'config' / 'speeds.yaml')}]))

    # ---- bag: its own low-priority process so disk writes do not compete with Leg-KILO (spec 9) ----
    if cfg['bag'] != 'off':
        topics = yaml.safe_load((share / 'config' / 'bag_topics.yaml').read_text())
        names = topics['light'] + (topics['full_extra'] if cfg['bag'] in ('full', 'diagnostic') else []) + list(EVENT_TOPICS)
        if mode == 'realtime':
            names += ['/map', '/per_nav_map', '/per_evidence_map', '/realtime/status',
                      '/realtime/mapping_status', '/realtime/cmd', '/realtime/map_command']
        if cfg['bag'] == 'diagnostic':
            names += topics['diagnostic_extra']
        if slam == 'liosam':
            names = [topic_names.LOC_TF if n == '/tf' else topic_names.LOC_TF_STATIC if n == '/tf_static' else n for n in names]
            names += [topic_names.LOC_SLAM_ODOM, topic_names.LIO_GLOBAL_ODOM_IN]
            if cfg['bag'] in ('full', 'diagnostic'):
                names += topics['external_lio_inputs']
        names = list(dict.fromkeys(names))
        actions.append(ExecuteProcess(cmd=['nice', '-n', '10', 'ros2', 'bag', 'record', '-o', str(run / 'bag' / 'rosbag'),
                                           *names], output='log', name='bag_record'))

    if web:
        actions.append(Node(package='go2_web', executable='web_server', name='web_server', output='screen', parameters=[{
            'host': cfg['web_host'], 'port': int(cfg['web_port']), 'mode': mode, 'workspace': str(ws),
            'map': cfg['map'] if mode == 'nav' else ''}]))

    # ---- shutdown: Leg-KILO results, lock ----
    actions.append(RegisterEventHandler(OnProcessExit(
        on_exit=lambda event, ctx: _runtime_exit(event, ctx, mode, run, kilo_share, started_s))))
    actions.append(RegisterEventHandler(OnShutdown(
        on_shutdown=lambda event, ctx: [run_event('STOP', run=run.name), _release(lock)])))
    return actions


def _runtime_exit(event, context, mode, run, kilo_share, started_s):
    """A realtime core exit stops its sole stack; never leave autonomous owners orphaned."""
    result = _on_exit(event, run, kilo_share, started_s)
    actions = [result] if result is not None else []
    if mode == 'realtime' and not context.is_shutdown:
        details = getattr(event.action, 'process_details', None) or {}
        name = str(details.get('name', ''))
        core = ('dev_bridge', 'dev_mid360', 'legkilo_node', 'loc_pose', 'per_scan', 'per_online_map',
                'per_evidence', 'task_realtime', 'task_executor', 'mot_nav', 'mot_recover',
                'mot_cmd_mux', 'safe_gate', 'realtime_map_origin')
        if any(name == n or name.startswith(n + '-') for n in core):
            actions += [run_event('REALTIME_CORE_EXIT', process=name, returncode=event.returncode),
                        Shutdown(reason='realtime core exited: ' + name)]
    return actions


def _on_exit(event, run, kilo_share, started_s):
    details = getattr(event.action, 'process_details', None) or {}
    name = str(details.get('name', ''))
    if name.startswith('lio_bridge'):        # the bridge wrote its submaps and global map itself (go2_loc/lio_bridge.py on_shutdown)
        if (run/'lio/attachment.json').exists() and yaml.safe_load((run/'run.yaml').read_text()).get('mode') == 'nav':
            return run_event('LIO_DETACHED', returncode=event.returncode, source='external mapper left running')
        if run_dir.lio_save_complete(run):
            return run_event('KILO_SAVED', returncode=0, process_returncode=event.returncode, saved='lio_bridge: verified completion marker and global map')
        return run_event('KILO_SAVE_FAILED', returncode=event.returncode, reason='lio_bridge did not finish writing its map')
    if not name.startswith('legkilo_node'):
        return None
    note = run_dir.collect_kilo(run, kilo_share, started_s)
    return run_event('KILO_SAVED', returncode=event.returncode, saved=note)


def _release(lock):
    run_dir.release_lock(lock)
    return LogInfo(msg='[run] lock released')


def generate_launch_description():
    return LaunchDescription([*[DeclareLaunchArgument(k, default_value=v) for k, v in ARGS.items()],
                              OpaqueFunction(function=stack)])
