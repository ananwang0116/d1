"""Current robot: project Leg-KILO + existing navigation/Web chain, front lidar only.

Use via the ownership-aware tools supervisor. Candidate mount is explicit; real
mapping accuracy and wheel dynamics require on-site verification. Default motion off.
"""
import atexit
import os
from pathlib import Path
import sys

import yaml
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, ExecuteProcess, LogInfo, OpaqueFunction, RegisterEventHandler, SetEnvironmentVariable, Shutdown
from launch.event_handlers import OnProcessExit, OnShutdown
from launch_ros.actions import Node

from go2_bringup import run_dir, wganavi_config
from go2_common import geometry, speeds
from go2_common.events import RUN_DIR_ENV, append_event_line, format_event
from go2_common.names import EVENT_TOPICS
GEOMETRY_ENV = 'GO2_GEOMETRY_FILE'  # Go2Node environment contract; launch needs no generated messages

ARGS = {'mode': 'map', 'enable_motion': 'false', 'enable_hardware': 'false',
        'manual': 'false', 'map': '', 'bag': 'light', 'web': 'true',
        'web_host': '127.0.0.1', 'web_port': '10086', 'verbose': 'false',
        'workspace': os.environ.get('WGANAVI_WORKSPACE', os.environ.get('GO2_WS', str(Path.cwd()))),
        'candidate_extrinsics': 'false', 'prepare_general_mode': 'false', 'slam': 'kilo',
        'self_filter_width_m': '0.0'}


def event(name, **fields):
    line = format_event('run', name, fields)
    append_event_line(line)
    return LogInfo(msg=line)


def stack(context):
    cfg = {key: context.launch_configurations[key] for key in ARGS}
    workspace = Path(cfg['workspace']).resolve()
    wganavi_config.validate(cfg, workspace)
    share = Path(get_package_share_directory('go2_bringup'))
    geometry_file, speeds_file = share/'config/wganavi_geometry.yaml', share/'config/wganavi_speeds.yaml'
    robot_geometry = geometry.load(geometry_file)
    problems = geometry.check(robot_geometry)
    if problems:
        raise RuntimeError('; '.join(problems))
    speed_limits = speeds.load(speeds_file)
    mount = yaml.safe_load((share/'config/wganavi_mount_candidate.yaml').read_text())
    mode = cfg['mode']
    motion = wganavi_config.boolean(cfg['enable_motion'])
    manual = wganavi_config.boolean(cfg['manual'])
    lock = workspace/'runs/.go2.lock'
    if lock.exists():
        # Main supervisor provides the first ownership boundary; launch refuses a second owner.
        raise RuntimeError(f'launch ownership lock exists: {lock}; inspect its owner before retrying')
    run = run_dir.create(workspace, mode, cfg, geometry_file, cfg['map'] if mode == 'nav' else '')
    candidate = workspace/'src/legkilo/config/wganavi_airy_candidate.yaml'
    self_filter_width = float(cfg['self_filter_width_m'])
    if not 0.0 <= self_filter_width <= 0.8:
        raise RuntimeError('self_filter_width_m must be between 0 and 0.8 m')
    lio_config = wganavi_config.write_lio_config(run, candidate, self_filter_width, robot_geometry, mount)
    wganavi_config.write_identity(run, workspace, [speeds_file, share/'config/wganavi_mount_candidate.yaml'])
    # Exclusive creation closes the check/create race between two launch invocations.
    with lock.open('x') as stream:
        stream.write(str(os.getpid()) + ' ' + Path('/proc/self/stat').read_text().rsplit(')', 1)[1].split()[19] + '\n')
    # Hold lock through child shutdown and SLAM export, rather than releasing at the first shutdown request.
    atexit.register(run_dir.release_lock, lock)
    os.environ[RUN_DIR_ENV] = str(run)
    run_dir.link_launch_log(run)
    actions = [SetEnvironmentVariable(RUN_DIR_ENV, str(run)),
               SetEnvironmentVariable('OPENBLAS_NUM_THREADS', '1'),
               SetEnvironmentVariable('OMP_NUM_THREADS', '1'),
               SetEnvironmentVariable('MKL_NUM_THREADS', '1'),
               SetEnvironmentVariable('NUMEXPR_NUM_THREADS', '1'),
               SetEnvironmentVariable(GEOMETRY_ENV, str(geometry_file)),
               SetEnvironmentVariable(speeds.SPEEDS_ENV, str(speeds_file)),
               SetEnvironmentVariable('ROS_LOG_DIR', str(run/'ros_log')),
               SetEnvironmentVariable('GO2_MISSIONS_DIR', str(workspace/'missions')),
               event('START', mode=mode, run=run.name, enable_motion=motion,
                     calibration='experimental_candidate', body_frame='IMU planar projection')]
    core = []
    def node(package, executable, name=None, parameters=None, **kwargs):
        action = Node(package=package, executable=executable, name=name or executable,
                      output='screen', parameters=parameters or [], **kwargs)
        actions.append(action)
        core.append(action)
        return action
    for rel, name in [('drivers/front_lidar/front_cloud.py', 'front_cloud'), ('drivers/body_imu/body_imu.py', 'body_imu')]:
        action = ExecuteProcess(cmd=[sys.executable, str(workspace/rel)], name=name, output='screen')
        actions.append(action)
        core.append(action)
    node('wganavi_sdk', 'dev_bridge', parameters=[{'enable_motion': motion,
         'enable_hardware': wganavi_config.boolean(cfg['enable_hardware']),
         'prepare_general_mode': motion and wganavi_config.boolean(cfg['prepare_general_mode']),
         'cmd_timeout_s': 0.3, 'max_vx_mps': max(speed_limits.forward_mps, speed_limits.back_mps),
         'max_vy_mps': speed_limits.manual_side_mps if manual else speed_limits.side_mps,
         'max_wz_radps': speed_limits.turn_radps}])
    lio = node('legkilo', 'legkilo_node', arguments=['--config_file='+str(lio_config), '--stderrthreshold=1'],
         sigterm_timeout='45', sigkill_timeout='5')
    node('go2_loc', 'loc_pose')
    def fixed(name, parent, child, xyz):
        node('tf2_ros', 'static_transform_publisher', name=name,
             arguments=['--x', str(xyz[0]), '--y', str(xyz[1]), '--z', str(xyz[2]),
                        '--roll', '0', '--pitch', '0', '--yaw', '0', '--frame-id', parent, '--child-frame-id', child])
    fixed('candidate_front_ground_tf', 'base_footprint', 'v5_front_ground',
          [mount['front_ground_x_m'], mount['front_ground_y_m'], mount['front_ground_z_m']])
    fixed('planar_base_tf', 'base_footprint', 'base', [0, 0, 0])
    node('go2_per', 'per_scan', parameters=[{'self_half_width_m': self_filter_width / 2.0,
         'self_sparse_extra_width_m': 0.08 if abs(self_filter_width - 0.6) < 1e-6 else 0.0,
         'obstacle_max_height_m': 0.7 if abs(self_filter_width - 0.6) < 1e-6 else 0.6,
         'map_max_height_m': 0.7 if abs(self_filter_width - 0.6) < 1e-6 else 0.6}])
    node('go2_mot', 'mot_cmd_mux')
    node('go2_safe', 'safe_gate', parameters=[{'manual': manual, 'mode': 'nav' if mode == 'realtime' else mode,
                                             'state_timeout_s': 2.5, 'min_move_mps': 0.02}])
    if mode in ('nav', 'realtime'):
        if mode == 'nav':
            node('go2_per', 'per_map', parameters=[{'yaml_filename': str(workspace/'maps'/cfg['map']/'map.yaml')}])
            node('go2_loc', 'loc_align')
            node('go2_loc', 'loc_map_check')
        else:
            fixed('realtime_map_origin', 'map', 'odom', [0, 0, 0])
            node('go2_per', 'per_online_map')
            node('go2_task', 'task_realtime', parameters=[{'enable_motion': motion}])
        node('go2_per', 'per_evidence' if mode == 'nav' else 'per_realtime_evidence', name='per_evidence',
             parameters=[{'dynamic_ttl_s': 5.0, 'static_ttl_s': 90.0, 'static_min_s': 3.0}])
        # Wheel-robot test values, independent of the legacy walking movement floor.
        node('go2_mot', 'mot_recover', parameters=[{'backup_speed_mps': 0.08, 'min_backup_mps': 0.02,
                                                  'turn_speed_radps': 0.3}])
        node('go2_task', 'task_executor', parameters=[{'missions_dir': str(workspace/'missions'),
                                                      'require_alignment': mode != 'realtime'}])
        # Optional diagnostic: camera loss or recorder exit must not stop navigation.
        actions.append(Node(package='go2_bringup', executable='plan_view_recorder', name='plan_view_recorder', output='screen'))
        node('go2_nav', 'mot_nav', parameters=[{'geometry_file': str(geometry_file), 'speeds_file': str(speeds_file), 'follower_min_move_mps': 0.15}])
    if cfg['bag'] != 'off':
        topics = yaml.safe_load((share/'config/bag_topics.yaml').read_text())
        names = topics['light'] + list(EVENT_TOPICS) + ['/imu_driver/imu_central']
        # Raw 3D point clouds (/front_lidar ~1.3 GB/min) are recorded only in full/diagnostic mode.
        if cfg['bag'] in ('full', 'diagnostic'):
            names += ['/front_lidar', '/dev_lidar_cloud', '/kilo_cloud_world']
        if cfg['bag'] == 'diagnostic':
            # Independent lidar IMU helps distinguish body-IMU axis/timing errors from lidar registration drift.
            names += ['/front_lidar/imu']
        if mode == 'realtime':
            names += ['/map', '/per_nav_map', '/per_evidence_map', '/realtime/status', '/realtime/mapping_status', '/realtime/cmd']
        bag = ExecuteProcess(cmd=['nice', '-n', '10', 'ros2', 'bag', 'record', '-o', str(run/'bag/rosbag'),
                                  *dict.fromkeys(names)], name='bag_record', output='log', sigterm_timeout='15')
        actions.append(bag)
        core.append(bag)
    if wganavi_config.boolean(cfg['web']):
        node('go2_web', 'web_server', parameters=[{'host': cfg['web_host'], 'port': int(cfg['web_port']),
             'mode': mode, 'workspace': str(workspace), 'map': cfg['map'] if mode == 'nav' else ''}])
    def exited(event_obj, ctx):
        if ctx.is_shutdown:
            return []
        return [event('CORE_EXIT', returncode=event_obj.returncode), Shutdown(reason='owned robot core exited')]
    for action in core:
        actions.append(RegisterEventHandler(OnProcessExit(target_action=action, on_exit=exited)))
    def lio_exited(event_obj, ctx):
        saved = wganavi_config.saved_maps(run)
        if saved:
            return [event('KILO_SAVED', returncode=0, process_returncode=event_obj.returncode, saved=','.join(saved))]
        return [event('KILO_SAVE_FAILED', returncode=event_obj.returncode, reason='no verified nonempty exported global PCD')]
    actions.append(RegisterEventHandler(OnProcessExit(target_action=lio, on_exit=lio_exited)))
    def stopped(event_obj, ctx):
        return [event('STOP', run=run.name)]
    actions.append(RegisterEventHandler(OnShutdown(on_shutdown=stopped)))
    return actions


def generate_launch_description():
    return LaunchDescription([*[DeclareLaunchArgument(k, default_value=v) for k, v in ARGS.items()],
                              OpaqueFunction(function=stack)])
