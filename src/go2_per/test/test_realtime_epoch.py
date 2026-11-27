"""Topic interleavings for online evidence, using a small in-memory ROS-free base."""
import ast
import json
import time
from pathlib import Path
from types import SimpleNamespace as NS
import numpy as np
from go2_per.realtime_logic import grid_epoch, grid_metadata, message_epoch

SOURCE=Path(__file__).parents[1]/'go2_per'/'realtime_evidence.py'

class Base:
    def on_map(self,msg):
        self.map_msg=msg;self.map_key=grid_metadata(msg)
        self.prior=np.asarray(msg.data,np.int8).reshape(msg.info.height,msg.info.width)
        self.grid=NS(reset=lambda:None,changed=True)


def evidence():
    cls=next(n for n in ast.parse(SOURCE.read_text()).body if isinstance(n,ast.ClassDef))
    env=dict(PerEvidence=Base,json=json,time=time,grid_epoch=grid_epoch,
             grid_metadata=grid_metadata,message_epoch=message_epoch)
    exec(compile(ast.Module(body=[cls],type_ignores=[]),str(SOURCE),'exec'),env)
    s=env['RealtimeEvidence'].__new__(env['RealtimeEvidence'])
    s.epoch=0;s.awaiting_epoch=False;s.map_msg=None;s.map_key=None;s.prior=None;s.grid=None
    s.obstacle={};s.free={};s.received={};s.last_consumed_stamp=-1;s.highest_seen_stamp=-1
    s.event=lambda *a,**k:None
    return s


def grid(epoch,value=0,origin=0.):
    return NS(header=NS(frame_id='map'),info=NS(width=2,height=2,resolution=.1,
      map_load_time=NS(sec=epoch//1_000_000_000,nanosec=epoch%1_000_000_000),
      origin=NS(position=NS(x=origin,y=0.),orientation=NS(x=0.,y=0.,z=0.,w=1.))),data=[value]*4)


def reset(epoch,floor=-1):
    return NS(data=json.dumps(dict(epoch=str(epoch),reason='jump',scan_floor=str(floor))))


def test_evidence_new_map_then_equal_or_old_reset_preserves_new_generation():
    s=evidence();s.on_map(grid(20));new=s.map_msg
    s.on_reset(reset(20));s.on_reset(reset(19))
    assert s.epoch==20 and s.map_msg is new and (s.prior==0).all()
    s.on_map(grid(19,value=100))
    assert s.map_msg is new and (s.prior==0).all()


def test_evidence_reset_before_map_blocks_old_map_and_consumed_scan_replay():
    s=evidence();s.on_map(grid(10));s.highest_seen_stamp=100
    s.on_reset(reset(11,105));s.on_map(grid(10))
    assert s.epoch==11 and s.grid is None and s.last_consumed_stamp==105
    s.on_map(grid(11,value=-1));assert (s.prior==-1).all()
    s.obstacle[104]=object();s.free[106]=object()
    current=s.map_msg;s.on_reset(reset(11,105))
    assert 104 not in s.obstacle and 106 in s.free and s.map_msg is current


def test_same_epoch_metadata_disagreement_blocks_until_new_generation():
    s=evidence();s.on_map(grid(10));s.on_map(grid(10,origin=1.))
    assert s.awaiting_epoch and (s.prior==-1).all()
    s.on_map(grid(10));assert s.awaiting_epoch
    s.on_map(grid(11,origin=1.))
    assert not s.awaiting_epoch and s.epoch==11 and s.map_key[-2:]==(1.,0.)


def test_epoch_roundtrips_browser_json_without_float_precision_loss():
    epoch=1_798_000_000_123_456_789
    token=json.loads(json.dumps(dict(epoch=str(epoch))))
    assert message_epoch(token)==epoch and grid_epoch(grid(epoch))==epoch
