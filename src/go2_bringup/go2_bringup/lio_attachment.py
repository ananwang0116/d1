"""Read-only snapshots of an ALREADY RUNNING owner's LIO-SAM. Never starts/stops its scripts or changes its parameters.

The adapter rotates the coordinates about the lidar optical origin (not about base). Our bridge must undo that axis rotation
before applying geometry.yaml. Scan the executable and its actual --params-file; a base config alone is not proof of runtime.
"""
import hashlib
import json
from pathlib import Path

import yaml
import numpy as np
from go2_common import geometry, names


def process_configs(binary, proc_root='/proc'):
    found = []
    for p in Path(proc_root).glob('[0-9]*/cmdline'):
        try:
            a = [x.decode() for x in p.read_bytes().split(b'\0') if x]
            if a and Path(a[0]).resolve() == Path(binary).resolve():
                files = [a[i+1] for i, x in enumerate(a[:-1]) if x == '--params-file']
                if not files:
                    raise RuntimeError(f'pid {p.parent.name} has no parameter file; cannot establish its coordinates')
                found.append((int(p.parent.name), files, a))
        except (OSError, UnicodeError):
            pass
    return found


def read_params(files):
    out = {}
    for f in files:
        d = yaml.safe_load(Path(f).read_text())
        for block in d.values():
            if isinstance(block, dict):
                out.update(block.get('ros__parameters', {}))
    return out


def snapshot(run, owner_root, geometry_file, proc_root='/proc'):
    root = Path(owner_root)
    mapper = process_configs(root/'install/lio_sam/lib/lio_sam/lio_sam_mapOptimization', proc_root)
    adapter = process_configs(root/'install/mid360_lio_adapter/lib/mid360_lio_adapter/mid360_lio_adapter', proc_root)
    if len(mapper) != 1 or len(adapter) != 1:
        raise RuntimeError('slam:=liosam attaches to the owner output only: start his Mid360 preprocessing and LIO-SAM first; '
                           f'need exactly one mapper and adapter, found {len(mapper)} / {len(adapter)}. Nothing of his is started or stopped here.')
    mp, ap = read_params(mapper[0][1]), read_params(adapter[0][1])
    # Command-line parameter overrides would make the file snapshot incomplete. Refuse rather than silently guess.
    for item in [mapper[0], adapter[0]]:
        if '-p' in item[2] or '--param' in item[2]:
            raise RuntimeError('external command-line parameter overrides cannot be verified; use an effective params file')
    if mp.get('pointCloudTopic') != names.MID360_POINTS_IN or mp.get('imuTopic') != names.MID360_IMU_ORIENTED:
        raise RuntimeError('external LIO inputs must be /mid360/points_lio and /mid360/imu_oriented; no automatic input substitution')
    rotated = bool(ap.get('apply_mount_rotation', False))
    if rotated:
        required = ['roll_deg', 'pitch_deg', 'yaw_deg', 'output_frame']
        if any(k not in ap for k in required):
            raise RuntimeError('external adapter mount rotation/frame is incomplete')
    source_frame = ap.get('output_frame') if rotated else 'livox_frame'
    if mp.get('lidarFrame') != source_frame or mp.get('baselinkFrame') != source_frame:
        raise RuntimeError('external LIO pose must refer to the adapter cloud frame; refusing an unverified body transform')
    A = np.array(geometry.rotation_rpy_deg(ap.get('roll_deg', 0.), ap.get('pitch_deg', 0.), ap.get('yaw_deg', 0.))).reshape(3, 3) if rotated else np.eye(3)
    g = geometry.load(geometry_file)
    R_bl = np.array(geometry.mid360_rotation(g)).reshape(3, 3)
    # p_adapter = A p_raw. The origin stays the optical origin; only its axes change.
    R_bv = R_bl @ A.T
    result = {'owner_root': str(root.resolve()), 'external_mapper_pid': mapper[0][0], 'external_adapter_pid': adapter[0][0],
              'mapper_start_ticks': (Path(proc_root)/str(mapper[0][0])/'stat').read_text().rsplit(')', 1)[1].split()[19],
              'pose_frame': mp.get('odometryFrame'), 'sensor_frame': source_frame,
              'R_base_sensor': R_bv.reshape(-1).tolist(), 't_base_sensor': geometry.mid360_translation(g),
              'R_adapter_raw': A.reshape(-1).tolist(), 'parameters': mp, 'adapter_parameters': ap,
              'export_service': names.LIO_SAVE_MAP, 'loop_closure': bool(mp.get('loopClosureEnableFlag', False)),
              'provenance': []}
    # The owner's save service prepends its OWN HOME to the requested path. Read only that variable, never dump its environment.
    env = (Path(proc_root)/str(mapper[0][0])/'environ').read_bytes().split(b'\0')
    home = next((x[5:].decode() for x in env if x.startswith(b'HOME=')), None)
    if not home:
        raise RuntimeError('cannot establish external export HOME; refusing an ambiguous save destination')
    result['export_home'] = home
    for f in mapper[0][1] + adapter[0][1]:
        p = Path(f)
        result['provenance'].append({'file': str(p.resolve()), 'sha256': hashlib.sha256(p.read_bytes()).hexdigest()})
    for item in [mapper[0], adapter[0]]:
        p = Path(item[2][0]);h = hashlib.sha256()
        with p.open('rb') as f:
            for b in iter(lambda:f.read(1024*1024), b''):
                h.update(b)
        result['provenance'].append({'executable': str(p.resolve()), 'sha256': h.hexdigest()})
    if run is None:
        return result
    return save_snapshot(run, result)


def save_snapshot(run, result):
    dest = Path(run)/'lio';dest.mkdir(parents=True, exist_ok=True)
    (dest/'attachment.json').write_text(json.dumps(result, ensure_ascii=False, indent=2))
    return dest/'attachment.json'
