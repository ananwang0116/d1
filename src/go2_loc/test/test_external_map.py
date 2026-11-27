import csv
import json
from pathlib import Path
import numpy as np
import pytest
from go2_loc import lio_core as c
from go2_loc.lio_export import export_destination
from go2_common import geometry


def pcl(path,fields,formats,arr):
    dt=np.dtype(list(zip(fields,formats)));a=np.zeros(len(arr),dt)
    for i,k in enumerate(fields):a[k]=arr[:,i]
    head=f'VERSION 0.7\nFIELDS {" ".join(fields)}\nSIZE {" ".join(str(a.dtype[k].itemsize) for k in fields)}\nTYPE {" ".join("F" for _ in fields)}\nCOUNT {" ".join("1" for _ in fields)}\nWIDTH {len(a)}\nHEIGHT 1\nPOINTS {len(a)}\nDATA binary\n'
    path.write_bytes(head.encode()+a.tobytes())


def test_loop_corrected_export_converts_sensor_axes_origin_and_trajectory(tmp_path):
    src=tmp_path/'external';src.mkdir();run=tmp_path/'runs/run';(run/'lio').mkdir(parents=True)
    # The owner has corrected an old wall to x=5; keep that corrected geometry, not an accumulated old x=6 cloud.
    pcl(src/'GlobalMap.pcd',['x','y','z','intensity'],['<f4']*4,np.array([[5,2,0,99],[5,3,1,88]],float))
    pcl(src/'transformations.pcd',['x','y','z','intensity','roll','pitch','yaw','time'],['<f4']*7+['<f8'],np.array([[1,2,3,0,0,0,0,10],[2,2,3,1,0,0,0,11]],float))
    n=c.convert_external_map(src,run,{'yaw0':0,'p0':[1,2,3]},np.eye(3),[.3,0,.1])
    assert n==2
    P=c.read_pcd_xyz(run/'kilo/kilo_lio/global_map/global_map.pcd')
    assert np.allclose(P,[[4,0,-3],[4,1,-2]])
    rows=list(csv.DictReader((run/'kilo/runtime/frontend_frames.csv').open()))
    assert float(rows[0]['tx'])==pytest.approx(-.3)
    assert float(rows[0]['tz'])==pytest.approx(-.1)
    assert float(rows[1]['tx'])==pytest.approx(.7)
    assert len(list(csv.DictReader((run/'kilo/runtime/submaps.csv').open())))==1


def test_export_destination_is_new_inside_our_home_run_and_not_arbitrary_folder(tmp_path,monkeypatch):
    home=tmp_path/'home';run=home/'go2_v3/runs/run';(run/'lio').mkdir(parents=True);(run/'lio/attachment.json').write_text('{}')
    d,request=export_destination(run,home)
    assert str(home)+request==str(d) and not d.exists()
    with pytest.raises(ValueError):export_destination(tmp_path/'someone_else',home)
    bad=home/'go2_v3/maps/map';bad.mkdir(parents=True)
    with pytest.raises(ValueError):export_destination(bad,home)
    from types import SimpleNamespace
    from go2_loc import lio_export
    monkeypatch.setattr(lio_export.uuid,'uuid4',lambda:SimpleNamespace(hex='fixed'))
    (run/'lio/export_fixed').mkdir()
    with pytest.raises(ValueError,match='existing'):export_destination(run,home)


def test_adapter_rotation_does_not_change_body_self_mask():
    from go2_per.per_logic import outside_body
    g=geometry.load(Path(__file__).resolve().parents[2]/'go2_bringup/config/geometry.yaml')
    Rbl=np.array(geometry.mid360_rotation(g)).reshape(3,3);tbl=np.array(geometry.mid360_translation(g))
    A=np.array(geometry.rotation_rpy_deg(-1.1,-61.4,180)).reshape(3,3);Rbv=Rbl@A.T
    body=np.array([[.2,.1,.1],[1.,.4,.3],[-.1,-.1,.2]])
    raw=(body-tbl)@Rbl;adapted=raw@A.T
    recovered=adapted@Rbv.T+tbl
    assert np.allclose(recovered,body)
    assert outside_body(recovered,g.body_half_length_m,g.body_half_width_m,.02).tolist()==[False,True,False]


def test_2d_converter_accepts_a_flat_external_floor(tmp_path):
    import importlib.util
    path=Path(__file__).resolve().parents[3]/'tools/run_to_2d_map.py'
    spec=importlib.util.spec_from_file_location('external_map_tool',path);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
    rng=np.random.default_rng(1)
    P=np.column_stack((rng.uniform(-3,3,(1000,2)),np.full(1000,-.32)))
    normal,offset,fraction=m.fit_floor(P,rng)
    assert abs(abs(normal[2])-1)<1e-6 and fraction>.9


def test_invalid_external_pose_is_not_used_to_establish_map_origin():
    from nav_msgs.msg import Odometry
    from go2_loc.lio_bridge import valid_pose
    m=Odometry()
    m.pose.pose.orientation.w=0.
    assert not valid_pose(m)
    m.pose.pose.orientation.w=1.
    assert valid_pose(m)
    m.pose.pose.position.z=float('nan')
    assert not valid_pose(m)


def test_export_success_is_invalidated_if_source_restarts_during_request(tmp_path,monkeypatch):
    from types import SimpleNamespace
    from go2_loc import lio_bridge
    results=[]
    fake=SimpleNamespace(runtime=tmp_path/'kilo/runtime',external_fault=False,
                         global_rebase=SimpleNamespace(ready=True),guard=SimpleNamespace(latched=None),
                         attachment={'owner_root':str(tmp_path/'owner')},
                         _save_result=lambda success,**fields:results.append((success,fields)))
    fake.check_external_source=lambda:setattr(fake,'external_fault',True)
    monkeypatch.setattr(lio_bridge.subprocess,'run',lambda *a,**kw:SimpleNamespace(returncode=0,stdout='success',stderr=''))
    lio_bridge.LioBridge.export_external_map(fake)
    assert results and results[0][0] is False and 'restarted' in results[0][1]['error']
