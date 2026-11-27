"""Offline execution of mapper guards; no ROS imports or processes."""
import ast
import json
import math
import time
from pathlib import Path
from types import SimpleNamespace as NS
import numpy as np
from go2_per.realtime_logic import ObservedMap

SOURCE=Path(__file__).parents[1]/'go2_per'/'online_mapping.py'


def method(name):
    cls=next(n for n in ast.parse(SOURCE.read_text()).body if isinstance(n,ast.ClassDef))
    fn=next(n for n in cls.body if isinstance(n,ast.FunctionDef) and n.name==name)
    env=dict(time=time,math=math,np=np,json=__import__('json'),String=lambda **kw:NS(**kw),
             Time=NS(from_msg=lambda stamp:('exact',stamp)),TransformException=LookupError)
    exec(compile(ast.Module(body=[fn],type_ignores=[]),str(SOURCE),'exec'),env)
    return env[name]


def test_mapper_does_not_consume_after_localisation_stream_goes_stale():
    calls=[]
    s=NS(check_alignment=lambda:True,loc_ok=True,loc_at=time.monotonic()-2.,
         consume_scan=lambda:calls.append('consume'),last_publish=time.monotonic())
    method('tick')(s)
    assert not calls
    s.loc_at=time.monotonic();method('tick')(s)
    assert calls==['consume']


def test_tf_missing_at_scan_stamp_never_falls_back_to_latest():
    queries=[]
    def lookup(*args):
        queries.append(args);raise LookupError('no same-stamp TF')
    stamp=NS(sec=123,nanosec=4)
    scan=NS(header=NS(stamp=stamp,frame_id='base_footprint'),angle_min=0.,angle_increment=.1)
    s=NS(last_consumed_stamp=-1,obstacles={123:scan},free={123:scan},received={},tf_buffer=NS(lookup_transform=lookup))
    s.received={(id(store),123):time.monotonic() for store in (s.obstacles,s.free)}
    method('consume_scan')(s)
    assert queries==[('map','base_footprint',('exact',stamp))]
    assert 123 in s.obstacles  # wait boundedly for that stamp, never use latest pose


def test_origin_reset_erases_observations_and_notifies_other_owners():
    events=[];published=[]
    s=NS(epoch=1,last_consumed_stamp=4,highest_seen_stamp=7,map=ObservedMap(20,20,.1,(-1.,-1.)),pose=(0,0,0),scan_at=1.,
         obstacles={1:object()},free={1:object()},received={1:2},
         reset_pub=NS(publish=lambda m:published.append(m.data)),event=lambda *a,**kw:events.append((a,kw)))
    s.map.seen[:]=True;s.map.score[:]=10
    method('reset_map')(s,'map_to_odom_changed')
    assert (s.map.grid()==-1).all() and s.pose is None
    assert not s.obstacles and not s.free and not s.received
    assert s.map_dirty and json.loads(published[0])==dict(epoch=str(s.epoch),reason='map_to_odom_changed',scan_floor='7')
    assert s.last_consumed_stamp==7


def test_unchanged_evidence_keeps_navigation_heartbeat_live():
    import array
    source=SOURCE.with_name('realtime_evidence.py')
    cls=next(n for n in ast.parse(source.read_text()).body if isinstance(n,ast.ClassDef))
    fn=next(n for n in cls.body if isinstance(n,ast.FunctionDef) and n.name=='publish')
    from go2_per.realtime_logic import navigation_grid
    env=dict(array=array,navigation_grid=navigation_grid)
    exec(compile(ast.Module(body=[fn],type_ignores=[]),str(source),'exec'),env)
    class Message:
        def __init__(self):self.header=NS()
    published=[]
    grid=NS(changed=False,expire=lambda:None,evidence=lambda:np.array([[-1,100]],np.int8))
    msg=Message();msg.info=object()
    s=NS(grid=grid,prior=np.array([[0,-1]],np.int8),map_msg=msg,
         get_clock=lambda:NS(now=lambda:NS(to_msg=lambda:'stamp')),
         ev_pub=NS(publish=lambda m:published.append(m)),nav_pub=NS(publish=lambda m:published.append(m)))
    env['publish'](s);env['publish'](s)
    assert len(published)==4 and list(published[-1].data)==[0,100]


def mapper_for_scan(x=0.,stamp=100):
    scan=NS(header=NS(stamp=NS(sec=0,nanosec=stamp),frame_id='base_footprint'),
            angle_min=0.,angle_increment=.1,ranges=[1.])
    s=NS(map=ObservedMap(),obstacles={stamp:scan},free={stamp:scan},received={},
         last_consumed_stamp=-1,highest_seen_stamp=stamp,pose=None,scan_at=-1e9,
         geometry=NS(body_half_length_m=.35,body_half_width_m=.2),
         tf_buffer=NS(lookup_transform=lambda *args:NS(transform=NS(translation=NS(x=x,y=0.),
             rotation=NS(x=0.,y=0.,z=0.,w=1.)))))
    s.received={(id(store),stamp):time.monotonic() for store in (s.obstacles,s.free)}
    return s,scan


def test_pose_outside_fixed_map_does_not_refresh_fusion_health():
    s,scan=mapper_for_scan(x=20.)
    method('consume_scan')(s)
    assert s.pose is None and s.scan_at<0 and s.bounds_failure=='pose_outside_map'
    assert s.map.rev==0 and s.last_consumed_stamp==100
    scan.header.stamp.nanosec=101
    s.tf_buffer.lookup_transform=lambda *a:NS(transform=NS(translation=NS(x=0.,y=0.),rotation=NS(x=0.,y=0.,z=0.,w=1.)))
    for store in (s.obstacles,s.free):method('store')(s,store,scan)
    method('consume_scan')(s)
    assert s.pose==(0.,0.,0.) and s.scan_at>0 and s.bounds_failure==''


def test_duplicate_consumed_scans_never_refresh_age_and_reset_preserves_floor():
    s,scan=mapper_for_scan()
    method('consume_scan')(s);first_age=s.scan_at;rev=s.map.rev
    for store in (s.obstacles,s.free):method('store')(s,store,scan)
    method('consume_scan')(s)
    assert s.scan_at==first_age and s.map.rev==rev and not s.obstacles and not s.free
    s.epoch=1;s.reset_pub=NS(publish=lambda m:None);s.event=lambda *a,**k:None
    s.highest_seen_stamp=105
    method('reset_map')(s,'reset')
    for store in (s.obstacles,s.free):method('store')(s,store,scan)
    assert not s.obstacles and not s.free and s.last_consumed_stamp==105
