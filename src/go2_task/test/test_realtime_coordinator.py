"""Exercise safety/metadata methods without importing ROS or launching devices."""
import ast
import json
import math
import time
from pathlib import Path
from types import SimpleNamespace as NS
import numpy as np
from go2_per.realtime_logic import ObservedMap, grid_metadata, grid_epoch, message_epoch, ClientLease

SOURCE=Path(__file__).parents[1]/'go2_task'/'realtime.py'

def methods(*names):
    tree=ast.parse(SOURCE.read_text())
    cls=next(n for n in tree.body if isinstance(n,ast.ClassDef) and n.name=='Realtime')
    module=ast.Module(body=[n for n in cls.body if isinstance(n,ast.FunctionDef) and n.name in names],type_ignores=[])
    env=dict(json=json,math=math,time=time,np=np,ObservedMap=ObservedMap,grid_metadata=grid_metadata,grid_epoch=grid_epoch,message_epoch=message_epoch)
    exec(compile(module,str(SOURCE),'exec'),env)
    return NS(**{name:env[name] for name in names})


def test_motion_disabled_rejects_point_explore_resume_before_dispatch():
    f=methods('on_command')
    for action in ('point','explore','resume'):
        s=NS(enable_motion=False,event=lambda *a,**k:None)
        f.on_command(s,NS(data=json.dumps(dict(action=action))))
        assert s.error=='motion_not_enabled'


def test_motion_disabled_allows_cancel_and_save():
    f=methods('on_command');calls=[]
    s=NS(enable_motion=False,stop=lambda *a:calls.append(a),event=lambda *a,**k:None)
    for action in ('manual','pause','stop'):
        f.on_command(s,NS(data=json.dumps(dict(action=action))))
        assert calls[-1][0]=='user_'+action
    # Save publishes through the mapper command channel rather than a movement path.
    env=methods('on_command')
    env.on_command.__globals__['String']=lambda **kw:NS(**kw)
    s.map_command=NS(publish=lambda m:calls.append(m.data))
    env.on_command(s,NS(data='{"action":"save"}'))
    assert calls[-1]=='save'


def coordinator():
    from types import MethodType
    names=('advance_epoch','reset_observation','on_reset','on_map','on_nav_map','on_mapping_status',
           'healthy','on_heartbeat','on_command')
    f=methods(*names)
    s=NS(map_key=None,nav_key=None,map=ObservedMap(),epoch=10,awaiting_epoch=False,
         nav_epoch=None,status_epoch=None,lease=ClientLease(),stops=[],
         loc_ok=True,loc_at=time.monotonic(),task_at=time.monotonic(),
         pose=None,scan_at=-1e9,nav_at=-1e9,mode='manual',enable_motion=False,
         event=lambda *a,**k:None)
    def stop(reason,*args):s.stops.append(reason);s.lease.owner=None;s.mode='paused'
    s.stop=stop
    for name in names:setattr(s,name,MethodType(getattr(f,name),s))
    return s


def map_message(origin=1.,epoch=10):
    return NS(header=NS(frame_id='map'),info=NS(width=2,height=3,resolution=.1,
      map_load_time=NS(sec=epoch//1_000_000_000,nanosec=epoch%1_000_000_000),
      origin=NS(position=NS(x=origin,y=2.),orientation=NS(x=0.,y=0.,z=0.,w=1.))),data=[0]*6)


def mapping_status(epoch=10,delay=0.,age=.01):
    return NS(data=json.dumps(dict(epoch=str(epoch),pose=[1.,2.,0.],scan_age_s=age,
       sent_monotonic_s=time.monotonic()-delay,map_rev=7,saved='')))


def test_metadata_updates_grid_geometry_and_invalidates_old_navigation():
    s=coordinator();first=map_message()
    s.on_map(first);s.on_nav_map(first)
    assert s.nav_key==s.map_key and s.map.origin.tolist()==[1.,2.]
    original=s.map;s.map.rev=7;s.on_map(first)
    assert s.map is original and s.map.rev==7
    s.on_map(map_message(3.,11))
    assert s.stops==['new_map_epoch'] and s.nav_key is None and s.pose is None
    s.on_nav_map(first)
    assert s.nav_key is None and s.nav_at<0


def test_bad_mapping_status_withholds_pose_instead_of_crashing():
    f=methods('on_mapping_status')
    for payload in ('garbage','{}','{"pose":[0,0,0],"scan_age_s":-1}'):
        s=NS(pose=(1,2,3))
        f.on_mapping_status(s,NS(data=payload))
        assert s.pose is None and s.scan_at<0


def test_reset_and_delayed_old_map_nav_status_cannot_restore_health():
    s=coordinator();old=map_message(epoch=10)
    s.on_map(old);s.on_nav_map(old);s.on_mapping_status(mapping_status())
    assert s.healthy()
    s.lease.heartbeat('operator',time.monotonic());s.lease.owner='operator'
    s.on_reset(NS(data=json.dumps(dict(epoch='11',reason='jump'))))
    s.on_map(old);s.on_nav_map(old);s.on_mapping_status(mapping_status())
    assert s.epoch==11 and not s.healthy() and s.pose is None
    assert not s.lease.beats and s.lease.owner is None
    s.on_map(map_message(epoch=11));s.on_nav_map(map_message(epoch=11))
    s.on_mapping_status(mapping_status(epoch=11))
    assert s.healthy()
    s.on_nav_map(old);s.on_mapping_status(mapping_status())
    assert s.healthy() and s.epoch==11  # stale messages cannot regress the active generation


def test_new_map_before_reset_and_old_reset_after_new_generation_are_idempotent():
    s=coordinator();s.on_map(map_message(epoch=11));s.on_nav_map(map_message(epoch=11))
    s.on_mapping_status(mapping_status(epoch=11));assert s.healthy()
    for epoch in (11,10):s.on_reset(NS(data=json.dumps(dict(epoch=str(epoch),reason='late'))))
    assert s.healthy() and s.epoch==11


def test_status_or_nav_arriving_before_new_map_establishes_reset_barrier():
    for first in ('status','nav'):
        s=coordinator();s.on_map(map_message(epoch=10));s.on_nav_map(map_message(epoch=10))
        s.on_mapping_status(mapping_status(epoch=10));assert s.healthy()
        if first=='status':s.on_mapping_status(mapping_status(epoch=11))
        else:s.on_nav_map(map_message(epoch=11))
        assert s.epoch==11 and not s.healthy()
        s.on_map(map_message(epoch=10));s.on_mapping_status(mapping_status(epoch=10))
        assert s.map_key is None and not s.healthy()
        s.on_map(map_message(epoch=11));s.on_nav_map(map_message(epoch=11))
        s.on_mapping_status(mapping_status(epoch=11));assert s.healthy()


def test_same_epoch_metadata_change_requires_new_generation():
    s=coordinator();s.on_map(map_message());s.on_nav_map(map_message())
    s.on_mapping_status(mapping_status());assert s.healthy()
    s.on_map(map_message(origin=3.));assert not s.healthy() and s.awaiting_epoch
    s.on_map(map_message());s.on_nav_map(map_message());s.on_mapping_status(mapping_status())
    assert not s.healthy()
    s.on_map(map_message(epoch=11));s.on_nav_map(map_message(epoch=11))
    s.on_mapping_status(mapping_status(epoch=11));assert s.healthy()


def test_queued_status_counts_transport_time_and_old_epoch_heartbeat_is_rejected():
    s=coordinator();s.on_map(map_message());s.on_nav_map(map_message())
    s.on_mapping_status(mapping_status(delay=.9))
    assert s.healthy()
    s.on_mapping_status(mapping_status(delay=2.6))
    assert not s.healthy() and time.monotonic()-s.scan_at>=2.5
    s.on_heartbeat(NS(data=json.dumps(dict(client='operator',epoch='9'))))
    assert not s.lease.beats
    s.on_heartbeat(NS(data=json.dumps(dict(client='operator',epoch='10'))))
    assert s.lease.fresh('operator',time.monotonic())
    s.on_reset(NS(data='{"epoch":"11","reason":"jump"}'))
    s.on_heartbeat(NS(data='{"epoch":"10","client":"operator"}'))
    assert not s.lease.beats


def test_old_epoch_automatic_command_is_rejected_even_with_motion_enabled():
    s=coordinator();s.enable_motion=True
    s.on_command(NS(data='{"action":"explore","epoch":"9","client":"operator"}'))
    assert s.error=='stale_command_epoch'
