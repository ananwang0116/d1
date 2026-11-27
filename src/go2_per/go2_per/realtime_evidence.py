"""Realtime profile of the existing evidence owner, isolated from fixed-map mode.

PerEvidence still owns observation scores, expiry and /per_evidence_map. This
online mapping profile converts the current observed map + recent evidence to the
sole /per_nav_map: unknown is blocked; measured occupied cells stay blocked
until the online mapper observes clear rays. Saved-map nav uses the original
PerEvidence unchanged, including its passable prior-wall policy.
"""
import array
import json
import time
import math
from rclpy.time import Time
from tf2_ros import TransformException
from go2_per.evidence_logic import frame_changed
from go2_msgs.msg import LocStatus
from std_msgs.msg import String
from go2_common.node import spin, EVENT_QOS, CMD_QOS
from go2_msgs.msg import Event
from go2_per.per_evidence import PerEvidence
from go2_per.realtime_logic import navigation_grid, grid_metadata, grid_epoch, message_epoch


class RealtimeEvidence(PerEvidence):
    def __init__(self):
        self.loc_ok=False;self.loc_at=-1e9;self.received={}
        self.epoch=0;self.awaiting_epoch=False
        self.last_consumed_stamp=-1;self.highest_seen_stamp=-1
        super().__init__(node_name="per_realtime_evidence")
        self.create_subscription(LocStatus,"/loc_status",self.on_loc,CMD_QOS)
        self.create_subscription(String,"/realtime/map_reset",self.on_reset,CMD_QOS)

    def on_loc(self,m):
        self.loc_ok=m.state==LocStatus.OK;self.loc_at=time.monotonic()

    def on_scan(self,store,msg):
        stamp=self.stamp_ns(msg)
        if msg.header.frame_id!="base_footprint" or stamp<=self.last_consumed_stamp:return
        self.highest_seen_stamp=max(self.highest_seen_stamp,stamp)
        super().on_scan(store,msg)
        self.received[(id(store),self.stamp_ns(msg))]=time.monotonic()
        self.received={k:v for k,v in self.received.items() if time.monotonic()-v<=1.}

    def check_alignment(self):
        try:t=self.tf_buffer.lookup_transform('map','odom',Time()).transform
        except TransformException:return
        q=t.rotation
        cur=(t.translation.x,t.translation.y,math.atan2(2*(q.w*q.z+q.x*q.y),1-2*(q.y*q.y+q.z*q.z)))
        if self.map_odom is not None and frame_changed(self.map_odom,cur)[0]:
            self.reset_evidence('map_to_odom_changed');self.awaiting_epoch=True
        self.map_odom=cur

    def process(self):
        for store in (self.obstacle,self.free):
            for stamp in list(store):
                if time.monotonic()-self.received.get((id(store),stamp),-1e9)>1.:
                    store.pop(stamp)
        for stamp in set(self.obstacle)&set(self.free):
            o,f=self.obstacle[stamp],self.free[stamp]
            if (len(o.ranges)!=len(f.ranges) or o.angle_min!=f.angle_min or o.angle_increment!=f.angle_increment):
                self.obstacle.pop(stamp);self.free.pop(stamp)
        if self.grid is not None:self.check_alignment()
        if not self.awaiting_epoch and self.loc_ok and time.monotonic()-self.loc_at<1.:
            before=set(self.obstacle)&set(self.free)
            super().process()
            consumed=before-(set(self.obstacle)&set(self.free))
            if consumed:self.last_consumed_stamp=max(self.last_consumed_stamp,max(consumed))

    def reset_evidence(self,reason):
        self.last_consumed_stamp=max(self.last_consumed_stamp,self.highest_seen_stamp)
        if self.grid is not None:self.grid.reset()
        self.obstacle.clear();self.free.clear();self.received.clear()
        if self.prior is not None:self.prior=self.prior.copy();self.prior.fill(-1)
        self.event("EVIDENCE_RESET",reason=reason)

    def advance_epoch(self,epoch,reason):
        self.reset_evidence(reason);self.epoch=epoch;self.awaiting_epoch=False
        self.map_key=None;self.map_msg=None;self.grid=None;self.prior=None;self.hard=None
        self.map_odom=None

    def on_reset(self,m):
        try:
            data=json.loads(m.data);epoch=message_epoch(data)
        except (ValueError,KeyError,TypeError):return
        # Equal means the map for this generation arrived first: do not erase it.
        if epoch>self.epoch:self.advance_epoch(epoch,data.get('reason','map_reset'))
        if epoch==self.epoch:
            try:floor=int(data.get('scan_floor',self.last_consumed_stamp))
            except (TypeError,ValueError):return
            self.last_consumed_stamp=max(self.last_consumed_stamp,floor)
            for store in (self.obstacle,self.free):
                for stamp in list(store):
                    if stamp<=self.last_consumed_stamp:store.pop(stamp)

    def publish(self):
        if self.grid is not None:
            self.grid.expire()
        # Publish a periodic navigation heartbeat even when observations are unchanged.
        if self.grid is None:
            return
        self.grid.changed=False
        evidence=self.grid.evidence()
        nav=navigation_grid(self.prior,evidence)
        # /map already marks the actually occupied body footprint observed-free.
        # Do not clear unseen neighbouring space to make a route artificially fit.
        for pub,data in ((self.ev_pub,evidence),(self.nav_pub,nav)):
            m=type(self.map_msg)()
            m.header.frame_id='map';m.header.stamp=self.get_clock().now().to_msg()
            m.info=self.map_msg.info;m.data=array.array('b',data.tobytes())
            pub.publish(m)

    def on_map(self,msg):
        try:key=grid_metadata(msg);epoch=grid_epoch(msg)
        except ValueError:return
        if epoch<self.epoch or (epoch==self.epoch and self.awaiting_epoch):return
        if epoch>self.epoch:self.advance_epoch(epoch,'new_map_epoch')
        if self.map_msg is not None and key!=grid_metadata(self.map_msg):
            self.reset_evidence('metadata_changed_without_epoch');self.awaiting_epoch=True
            return
        super().on_map(msg)
        if self.grid is not None:self.grid.changed=True


def main():
    spin(RealtimeEvidence)
