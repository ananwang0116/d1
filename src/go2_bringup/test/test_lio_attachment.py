import json
from pathlib import Path
import numpy as np
import pytest
import yaml
from go2_bringup import lio_attachment as a
from go2_common import geometry

GEOM = Path(__file__).resolve().parents[1]/'config/geometry.yaml'


def owner(tmp):
    root=tmp/'owner';proc=tmp/'proc';proc.mkdir()
    mp={'pointCloudTopic':'/mid360/points_lio','imuTopic':'/mid360/imu_oriented',
        'lidarFrame':'mid360_lio_level','baselinkFrame':'mid360_lio_level','odometryFrame':'odom','loopClosureEnableFlag':True}
    ap={'apply_mount_rotation':True,'roll_deg':-1.1,'pitch_deg':-61.4,'yaw_deg':180.,'output_frame':'mid360_lio_level'}
    for pid,pkg,exe,params in [(101,'lio_sam','lio_sam_mapOptimization',mp),(102,'mid360_lio_adapter','mid360_lio_adapter',ap)]:
        binary=root/f'install/{pkg}/lib/{pkg}/{exe}';binary.parent.mkdir(parents=True);binary.write_text('binary')
        cfg=root/(exe+'.yaml');cfg.write_text(yaml.safe_dump({'/**':{'ros__parameters':params}}))
        p=proc/str(pid);p.mkdir();(p/'cmdline').write_bytes(b'\0'.join(x.encode() for x in [str(binary),'--ros-args','--params-file',str(cfg)])+b'\0')
        (p/'stat').write_text(f'{pid} (mapper) S '+ ' '.join(['0']*18+['12345']+['0']*5))
        (p/'environ').write_bytes(('HOME='+str(tmp)+'\0').encode())
    return root,proc


def test_attachment_snapshots_actual_running_input_frames_without_changing_owner(tmp_path):
    root,proc=owner(tmp_path);before={p:p.read_bytes() for p in root.rglob('*') if p.is_file()}
    f=a.snapshot(tmp_path/'run',root,GEOM,proc);d=json.loads(f.read_text())
    g=geometry.load(GEOM);Rbl=np.array(geometry.mid360_rotation(g)).reshape(3,3)
    A=np.array(geometry.rotation_rpy_deg(-1.1,-61.4,180)).reshape(3,3)
    Rbv=np.array(d['R_base_sensor']).reshape(3,3)
    assert np.allclose(Rbv@A,Rbl)       # rotating adapter cloud through bridge == raw cloud through our original TF
    assert d['parameters']['loopClosureEnableFlag'] is True
    assert d['mapper_start_ticks']=='12345'
    assert before=={p:p.read_bytes() for p in root.rglob('*') if p.is_file()}


def test_attachment_refuses_absent_duplicate_or_unverifiable_external_inputs(tmp_path):
    root,proc=owner(tmp_path)
    (proc/'101/cmdline').unlink()
    with pytest.raises(RuntimeError,match='start his'):a.snapshot(None,root,GEOM,proc)
    (proc/'101/cmdline').write_bytes((str(root/'install/lio_sam/lib/lio_sam/lio_sam_mapOptimization')+'\0--params-file\0'+str(root/'lio_sam_mapOptimization.yaml')+'\0-p\0imuTopic:=/dev_imu\0').encode())
    with pytest.raises(RuntimeError,match='overrides'):a.snapshot(None,root,GEOM,proc)


def test_lio_launch_attaches_without_starting_owner_executables():
    text=(Path(__file__).resolve().parents[1]/'launch/go2.launch.py').read_text()
    assert 'lio_attachment.snapshot(None' in text
    assert 'SetRemap(src=\'/tf\'' in text
    assert 'run_dir.write_lio_config(run' not in text
    assert 'additional_env={\'LD_LIBRARY_PATH\'' not in text
