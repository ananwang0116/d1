"""Experimental front-only robot configuration; never treats candidates as calibration."""
import os
from pathlib import Path
import uuid
import yaml


def boolean(value):
    if value not in ('true', 'false'):
        raise ValueError(f'expected true or false, got {value!r}')
    return value == 'true'


def validate(cfg, workspace):
    mode = cfg['mode']
    if mode not in ('map', 'nav', 'realtime'):
        raise ValueError('mode must be map, nav or realtime')
    if cfg.get('slam', 'kilo') != 'kilo':
        raise ValueError('this robot entry uses only the project Leg-KILO')
    if not boolean(cfg['candidate_extrinsics']):
        raise ValueError('front optical extrinsics are experimental; explicitly set candidate_extrinsics:=true for site testing')
    if boolean(cfg['manual']) and mode != 'map':
        raise ValueError('manual:=true requires mode:=map')
    if boolean(cfg['enable_motion']):
        if not boolean(cfg['enable_hardware']):
            raise ValueError('enable_motion requires enable_hardware')
        if os.environ.get('WGANAVI_EXCLUSIVE_CHECKED') != '1':
            raise ValueError('motion requires the ownership-aware Web supervisor')
    if cfg['bag'] not in ('off', 'light', 'full', 'diagnostic'):
        raise ValueError('bag must be off, light, full or diagnostic')
    if mode == 'nav':
        name = cfg['map']
        if not name or Path(name).name != name or name in ('.', '..'):
            raise ValueError('map must be a simple saved map name')
        if not (workspace / 'maps' / name / 'map.yaml').is_file():
            raise ValueError(f'saved map not found: {name}')
    for rel in ('drivers/front_lidar/front_cloud.py', 'drivers/body_imu/body_imu.py'):
        if not (workspace / rel).is_file():
            raise ValueError(f'missing project sensor adapter: {rel}')


def write_lio_config(run, candidate, self_filter_width=0.0, geometry=None, mount=None):
    """Raw points + SI body IMU only. No ground-offset cloud may feed this estimator."""
    data = yaml.safe_load(Path(candidate).read_text())
    data.update(lidar_topic='/front_lidar', imu_topic='/dev_imu',
                temp_result_save_folder='wganavi_' + uuid.uuid4().hex,
                auto_save_root=str(run / 'kilo'))
    if self_filter_width:
        if not (geometry is not None and mount is not None and 0 < self_filter_width <= 0.8):
            raise ValueError('Airy self-filter requires valid geometry, mount and width')
        data.update(airy_self_filter_enabled=True,
                    airy_self_filter_front_x_m=float(mount['front_ground_x_m']),
                    airy_self_filter_front_y_m=float(mount['front_ground_y_m']),
                    airy_self_filter_lidar_height_m=float(mount['assumed_lidar_height_m']),
                    airy_self_filter_half_length_m=float(geometry.body_half_length_m) + 0.02,
                    airy_self_filter_half_width_m=float(self_filter_width) / 2.0,
                    airy_self_filter_sparse_extra_width_m=0.08 if abs(self_filter_width - 0.6) < 1e-6 else 0.0,
                    airy_self_filter_min_z_m=-0.2, airy_self_filter_max_z_m=0.8)
    target = run / 'kilo' / 'config.yaml'
    with target.open('x') as stream:
        stream.write('# EXPERIMENTAL mount candidate; not an independently calibrated optical extrinsic.\n')
        yaml.safe_dump(data, stream, sort_keys=False)
    return target


def saved_maps(run):
    """Verify nonempty PCD headers after estimator exit; never invent save success from exit alone."""
    found = []
    for path in sorted((run/'kilo').glob('kilo_*/global_map/global_map.pcd')):
        try:
            with path.open('rb') as stream:
                for _ in range(100):
                    line = stream.readline(4096)
                    if line.startswith(b'POINTS '):
                        if int(line.split()[1]) > 0:
                            found.append(str(path))
                        break
                    if not line or line.startswith(b'DATA '):
                        break
        except (OSError, ValueError, IndexError):
            continue
    return found


def write_identity(run, workspace, snapshots):
    """Fingerprint estimator/SDK/adapters as well as go2 packages, excluding runtime data."""
    import hashlib
    paths = set()
    suffixes = {'.py', '.cc', '.cpp', '.c', '.hpp', '.h', '.yaml', '.xml', '.txt', '.cmake'}
    excluded = {'build', 'install', 'log', 'logs', 'result', 'runs', '__pycache__', '.git'}
    roots = [workspace/'src/legkilo', workspace/'src/wganavi_sdk', workspace/'drivers']
    roots += sorted((workspace/'src').glob('go2_*'))
    for root in roots:
        if not root.is_dir():
            continue
        for path in root.rglob('*'):
            if path.is_file() and path.suffix in suffixes and not excluded.intersection(path.relative_to(root).parts):
                paths.add(path)
    digest = hashlib.sha256()
    for path in sorted(paths):
        digest.update(str(path.relative_to(workspace)).encode() + b'\0')
        digest.update(path.read_bytes())
        digest.update(b'\0')
    meta = run/'run.yaml'
    info = yaml.safe_load(meta.read_text())
    info['source_extended'] = {'sha256': digest.hexdigest(), 'files': len(paths),
        'scope': 'go2 packages, Leg-KILO source/config, current SDK package, drivers; excludes runtime data and binaries'}
    for path in snapshots:
        with (run/path.name).open('xb') as stream:
            stream.write(path.read_bytes())
    tmp = run/'run.yaml.identity.tmp'
    with tmp.open('x') as stream:
        yaml.safe_dump(info, stream, sort_keys=False, allow_unicode=True)
    tmp.replace(meta)
