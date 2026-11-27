"""Observed-only mapper. Owns /map, never publishes a goal or motion command."""
import array
import json
import math
import os
import time
from pathlib import Path
import cv2
import numpy as np
import yaml
from nav_msgs.msg import OccupancyGrid
from sensor_msgs.msg import LaserScan
from go2_msgs.msg import LocStatus, Event
from std_msgs.msg import String
from rclpy.time import Time
from rclpy.clock import Clock, ClockType
from rclpy.qos import QoSProfile, DurabilityPolicy
from tf2_ros import Buffer, TransformListener, TransformException
from go2_common.node import Go2Node, CMD_QOS, SENSOR_QOS, EVENT_QOS, spin
from go2_per.realtime_logic import ObservedMap
from go2_per.evidence_logic import frame_changed
MAP_QOS=QoSProfile(depth=1,durability=DurabilityPolicy.TRANSIENT_LOCAL)


class OnlineMapper(Go2Node):
    def __init__(self):
        super().__init__('per_online_map','per')
        self.map=ObservedMap()
        self.epoch=time.time_ns();self.last_consumed_stamp=-1;self.highest_seen_stamp=-1
        self.bounds_failure=""
        self.obstacles,self.free={},{}
        self.pose=None;self.scan_at=-1e9;self.loc_ok=False
        self.loc_at=-1e9;self.map_odom=None;self.received={}
        self.reset_pub=self.create_publisher(String,"/realtime/map_reset",CMD_QOS)
        self.map_dirty=True;self.last_publish=-1e9;self.saved=''
        self.tf_buffer=Buffer();self.tf_listener=TransformListener(self.tf_buffer,self)
        self.map_pub=self.create_publisher(OccupancyGrid,'/map',MAP_QOS)
        self.status_pub=self.create_publisher(String,'/realtime/mapping_status',CMD_QOS)
        self.create_subscription(LaserScan,'/per_obstacle_scan',lambda m:self.store(self.obstacles,m),SENSOR_QOS)
        self.create_subscription(LaserScan,'/per_free_scan',lambda m:self.store(self.free,m),SENSOR_QOS)
        self.create_subscription(LocStatus,'/loc_status',self.on_loc,CMD_QOS)
        self.create_subscription(Event,'/loc_event',self.on_loc_event,EVENT_QOS)
        self.create_subscription(String,'/realtime/map_command',self.command,CMD_QOS)
        self.create_timer(.2,self.tick,clock=Clock(clock_type=ClockType.STEADY_TIME))
        self.publish_maps()
        self.event('START', source='scans_only', out='/map', frame='map')
        self.event('ONLINE_MAP_START',source='scans_only',width=self.map.w,height=self.map.h,resolution=self.map.res)

    def on_loc(self,m):
        self.loc_ok=m.state==LocStatus.OK
        self.loc_at=time.monotonic()

    def reset_map(self,reason):
        self.epoch=max(time.time_ns(),self.epoch+1)
        self.last_consumed_stamp=max(self.last_consumed_stamp,self.highest_seen_stamp)
        self.map.reset();self.pose=None;self.scan_at=-1e9;self.bounds_failure=""
        self.obstacles.clear();self.free.clear();self.received.clear();self.map_dirty=True
        self.reset_pub.publish(String(data=json.dumps(dict(epoch=str(self.epoch),reason=reason,scan_floor=str(self.last_consumed_stamp)))))
        self.event('ONLINE_MAP_RESET',reason=reason)

    def on_loc_event(self,m):
        if m.name=='JUMP':self.reset_map('localisation_jump')

    def check_alignment(self):
        try:
            t=self.tf_buffer.lookup_transform('map','odom',Time()).transform
        except TransformException:
            return False
        q=t.rotation
        cur=(t.translation.x,t.translation.y,math.atan2(2*(q.w*q.z+q.x*q.y),1-2*(q.y*q.y+q.z*q.z)))
        if self.map_odom is not None and frame_changed(self.map_odom,cur)[0]:
            self.reset_map('map_to_odom_changed')
        self.map_odom=cur
        return True

    def command(self,m):
        if m.data=='save':
            try:self.save()
            except (OSError,ValueError) as exc:self.event('MAP_SAVE_FAILED',reason=str(exc))

    def tick(self):
        if self.check_alignment() and self.loc_ok and time.monotonic()-self.loc_at<1.:self.consume_scan()
        now=time.monotonic()
        if now-self.last_publish<.5:return
        if self.map_dirty:self.publish_maps()
        self.last_publish=now
        self.status_pub.publish(String(data=json.dumps(dict(pose=self.pose,scan_age_s=now-self.scan_at,
            map_rev=self.map.rev,saved=self.saved,epoch=str(self.epoch),
            sent_monotonic_s=now,bounds_failure=self.bounds_failure))))

    def store(self, store, msg):
        key = msg.header.stamp.sec*1_000_000_000+msg.header.stamp.nanosec
        if key<=self.last_consumed_stamp:return
        self.highest_seen_stamp=max(self.highest_seen_stamp,key)
        store[key] = msg
        self.received[(id(store),key)]=time.monotonic()
        while len(store)>6:
            old=min(store);store.pop(old);self.received.pop((id(store),old),None)

    def consume_scan(self):
        for key in sorted(set(self.obstacles)&set(self.free), reverse=True):
            if key<=self.last_consumed_stamp:continue
            o, f = self.obstacles[key], self.free[key]
            if any(time.monotonic()-self.received.get((id(store),key),-1e9)>1. for store in (self.obstacles,self.free)):
                continue
            if (o.header.frame_id != "base_footprint" or f.header.frame_id != o.header.frame_id or
                o.angle_min != f.angle_min or o.angle_increment != f.angle_increment):
                continue
            try:
                t = self.tf_buffer.lookup_transform('map','base_footprint',Time.from_msg(o.header.stamp)).transform
            except TransformException:
                continue
            q=t.rotation
            yaw=math.atan2(2*(q.w*q.z+q.x*q.y),1-2*(q.y*q.y+q.z*q.z))
            pose=(t.translation.x,t.translation.y,yaw)
            if not all(math.isfinite(v) for v in pose):continue
            angles=o.angle_min+np.arange(len(o.ranges))*o.angle_increment
            if (len(o.ranges)!=len(f.ranges) or not len(o.ranges) or
                not math.isfinite(o.angle_min) or not math.isfinite(o.angle_increment)):
                continue
            updated=self.map.update(pose, angles, np.asarray(o.ranges), np.asarray(f.ranges),
                            (self.geometry.body_half_length_m,self.geometry.body_half_width_m))
            self.last_consumed_stamp=key
            if updated:
                self.map_dirty = True
                self.pose,self.scan_at=pose,time.monotonic();self.bounds_failure=""
            else:
                self.pose=None;self.scan_at=-1e9;self.bounds_failure="pose_outside_map"
            for store in (self.obstacles,self.free):
                for old in [k for k in store if k<=key]:
                    store.pop(old);self.received.pop((id(store),old),None)
            return

    def grid_message(self, data):
        m=OccupancyGrid()
        m.header.frame_id='map';m.header.stamp=self.get_clock().now().to_msg()
        m.info.map_load_time.sec,m.info.map_load_time.nanosec=divmod(self.epoch,1_000_000_000)
        m.info.width=self.map.w;m.info.height=self.map.h;m.info.resolution=self.map.res
        m.info.origin.position.x=float(self.map.origin[0]);m.info.origin.position.y=float(self.map.origin[1])
        m.info.origin.orientation.w=1.
        m.data=array.array('b',data.tobytes())
        return m

    def publish_maps(self):
        self.map_pub.publish(self.grid_message(self.map.grid()))
        self.map_dirty=False

    def save(self):
        run=Path(os.environ['GO2_RUN_DIR'])
        folder=run/'maps'/str(time.time_ns())
        folder.mkdir(parents=True)
        grid=self.map.grid()
        image=np.where(grid<0,205,np.where(grid>=65,0,254)).astype(np.uint8)
        if not cv2.imwrite(str(folder/'map.pgm'),np.flipud(image)):
            raise ValueError('map_save_failed')
        meta=dict(image='map.pgm',resolution=self.map.res,origin=[*self.map.origin.tolist(),0.],
                  negate=0,occupied_thresh=.65,free_thresh=.196)
        (folder/'map.yaml').write_text(yaml.safe_dump(meta))
        self.saved=str(folder/'map.yaml')
        self.event('REALTIME_MAP_SAVED', path=self.saved)


def main():
    spin(OnlineMapper)
