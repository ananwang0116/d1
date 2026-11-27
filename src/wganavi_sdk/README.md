# wganavi RobotSDK bridge

`dev_bridge` connects project `/safe_cmd_vel` (ROS FLU physical m/s and rad/s)
to the existing board RobotSDK, publishes `/dev_state`, and accepts Trigger
`/dev_stop`. It does not publish TF, odometry, IMU or lidar data. SDK write waits
run in a separate worker, never in ROS spin or SDK callbacks.

Default `enable_hardware:=false` is an inert state publisher: no SDK client,
connection, control request, or velocity subscription. State remains faulted and
unknown. This allows the project's Web/SLAM to operate without motion.

Hardware execution requires BOTH `enable_hardware:=true` and
`enable_motion:=true`, plus the project's exclusive supervisor. An explicitly
requested `stationary_probe_s` > 0 (maximum 60s) replaces the motion flag and
creates no velocity subscriber; it sends only zeros after control is verified.
The probe still requires all supervisor evidence. The supervisor provides:

- `WGANAVI_EXCLUSIVE_CHECKED=1`
- `WGANAVI_SUPERVISOR_PID`, a live same-UID ancestor PID
- `WGANAVI_SUPERVISOR_HEARTBEAT`, a same-UID regular file, mode 0600, containing
  current CLOCK_MONOTONIC seconds; refresh atomically at least every 0.2s

A missing/invalid heartbeat or age >=1s faults the session. Parent death also
signals the bridge. No automatic reconnection, standing, e-stop recovery, implicit mode
change, or APP preemption is performed. Explicit `prepare_general_mode:=true`
is described below. SDK TakeControl ACK plus state ownership
are required; SetSpeed(1) ACK plus a newer LOW state are required. Unexpected
ownership, emergency, fault, mode, head direction, or speed changes fault the
session; native 1Hz state expires after 2.5s. State is published at 20Hz but
`state_age_s` retains its real source age. Pose/height/attitude/foot-force are
NaN and gait_type=255 because RobotState does not provide these values. SDK pose
fusion is not enabled. `error_code=-1` is bridge interlock, not a vendor code.

The official SDK table maps LOW Move values to forward 1m/s, lateral .5m/s,
yaw 1.5rad/s. Commands are divided by these values, not passed as raw m/s.
Local SDK headers contain Move and SetSpeed, **not MoveVelocity**. This mapping
has not yet been measured on this device/firmware; a PC fake cannot verify it.
References (read 2026-11-16):
https://github.com/zsibot/genisom_robot_sdk/blob/main/docs/zh/sdk_type_zh.md#speedlevel--速度等级
https://github.com/zsibot/genisom_robot_sdk/blob/main/docs/zh/sdk_client_api_zh.md#move--移动

Default requested limits are .1m/s longitudinal/lateral and .2rad/s yaw;
`max_vx_mps`, `max_vy_mps`, `max_wz_radps` may lower these, or raise them only to
hard ceilings .5/.5/.5. `cmd_timeout_s` defaults .25s, may not exceed .3s;
independent hard policy expires at .25s. Missing input sends zero while the
session remains healthy. `/dev_stop` latches stop and exits; its response means
queued, not physical stop confirmed. Cleanup sends zero only while still SDK
owner, then requires ReleaseControl ACK AND non-SDK state before success.
Connection/control loss cannot guarantee a physical stop; it reports failure.

## Build and offline evidence

Use current board headers in `drivers/robotsdk/include`, link the already
installed library. Set `-DROBOT_SDK_LIBRARY=/existing/path/librobot_sdk.so` if not
found. Do not replace vendor library or install system packages for this bridge.

PC 2026-11-16 build linked only `test/fake_sdk.cpp`, which implements the **real
headers** without network I/O, against actual ROS Humble and generated go2_msgs:

```
g++ -std=c++17 -pthread -fPIC -shared -I drivers/robotsdk/include \
  src/wganavi_sdk/test/fake_sdk.cpp -o /tmp/wganavi_sdk_offline/librobot_sdk_fake.so
source /opt/ros/humble/setup.bash
cmake -S src/wganavi_sdk -B /tmp/wganavi_sdk_offline/build \
  -DPython3_EXECUTABLE=/usr/bin/python3 \
  -Dgo2_msgs_DIR=/home/an/go2_v5/install/go2_msgs/share/go2_msgs/cmake \
  -DROBOT_SDK_LIBRARY=/tmp/wganavi_sdk_offline/librobot_sdk_fake.so
cmake --build /tmp/wganavi_sdk_offline/build -j2
export LD_LIBRARY_PATH=/home/an/go2_v5/install/go2_msgs/lib:$LD_LIBRARY_PATH
export PYTHONPATH=/home/an/go2_v5/install/go2_msgs/local/lib/python3.10/dist-packages:$PYTHONPATH
ROS_DOMAIN_ID=79 ROS_LOCALHOST_ONLY=1 RMW_IMPLEMENTATION=rmw_fastrtps_cpp \
  /usr/bin/python3 -m pytest -q src/wganavi_sdk/test/test_bridge_fake.py
```

Meaningful cross-process checks: no hardware by default; mandatory supervisor;
stationary probe all-zero despite published nonzero commands; physical scaling
and stale input stop; APP owner refusal; Take and LOW ACK absence; fault stop
and release; ownership loss never commands new owner; expired supervisor stop;
release ACK without changed ownership is failure; 1Hz real age preserved across
20Hz ROS publications and unknown fields stay unknown.

Preserved failed attempts: initial CMake lacked go2_msgs setup (this copied
install has no local_setup.bash), resolved by explicit go2_msgs_DIR; first
runtime test lacked runtime typesupport library path, 6 failed/4 exited early,
resolved by LD_LIBRARY_PATH. The second 10-test run passed in 19.01s; the third
11-test run passed in 21.30s. Later inert-mode and strict-gate edits are covered
by the final run below. No board access or robot commands occurred in this
agent's work. Test processes are created/terminated individually by Popen and
waited; no pattern killing or system/service changes.

Final inert/strict-gate run: **12 passed in 21.95s**. A subsequent added initial
state diagnostic log and explicit iostream include compiled successfully; these
are diagnostics only. Test source and fake library remain offline-only and are
not installed by CMake. Standard project record/index were not edited by this
agent because its allowed writes were limited to this new package and driver
source/tests; main agent owns the dated consolidated record.


## 2026-11-16 real-board GENERAL prerequisite investigation

Main agent's first real zero-velocity probe (this agent did not connect) reported
TakeControl success, source=2, emergency statuses=1/1, head=1, speed=1,
sport=3 and motion=7. The bridge correctly refused to claim GENERAL readiness.
Release confirmation failed; its earlier generic log did not distinguish
missing ACK, rejected ACK or unchanged state. No cause is established.

Matching official **v0.1.0** docs, not current-main assumptions:
https://github.com/zsibot/genisom_robot_sdk/blob/v0.1.0/docs/zh/sdk_client_api_cn.md
(SetMode section lines 397–415) specifies `SetMode(1)` GENERAL, 2 in-place,
3 stair. The matching `example/control.cpp` OnMode example also maps 1 to
General. SetMode exists in local copied headers and the same-tag headers.
It is a motion-mode command, not StandUp; the documentation does **not** promise
that switching mode cannot change leg stance or cause physical adjustment.
A probe with explicit mode preparation must not be described as wholly passive
or as guaranteeing no actuation.

Added default-false `prepare_general_mode`. Only after successful Take ACK,
fresh SDK-owner state, both emergency statuses released, HEAD orientation,
no fault/loss/I/O error does it issue SetMode(1), when needed. It requires both
OnMode(1) and newer GENERAL state before LOW setup. No StandUp or emergency
recovery is issued. A stationary probe still rejects all ROS velocity inputs and
sends only zero Move values; mode change itself may adjust posture.

Ownership sources:
https://github.com/zsibot/genisom_robot_sdk/blob/v0.1.0/docs/zh/sdk_control_ownership_cn.md
contains APP-vs-SDK precedence but no promise about control_source clearing on
Release. Current documentation explicitly describes control_source as current
owner for auxiliary consistency checks, and Release ACK as business result:
https://github.com/zsibot/genisom_robot_sdk/blob/main/docs/zh/sdk_control_ownership_zh.md
There is no evidence it means last command source. Do not reinterpret it or
weaken release confirmation based on the single inconclusive probe.

Diagnostics now preserve actual Take/Release ACK presence, raw error_code and
reason, plus post-release source/state age/connection/control-lost/write error.
SDK callbacks only copy these details; printing occurs on the worker thread.
Official v0.1.0 header SHA256 retrieved for comparison:
`eea86b5f8bafad8324d65eab5a49d609a6d0df7747f06414cb0cdffdc7f51434`.
This does not claim the board library is byte-identical; local headers include
additional nav_mapping methods. Unknown tag docs filenames initially returned
404; GitHub tree showed old names use `_cn.md`, then the relevant docs were
retrieved successfully. No threshold was relaxed.

GENERAL/ACK diagnostics final offline run: **15 passed in 31.30s**. This covers
all original behaviours plus explicit STAIR→GENERAL success, no implicit mode
change, and missing mode ACK preventing LOW setup/motion. Real firmware mode
transition, physical stance response, and Release ACK/state semantics remain
main agent's device verification scope.

## Release ACK missing: independent review after second real probe

Main reported GENERAL preparation and LOW readiness succeeded, then five
seconds of zero velocity. Release write succeeded but no ACK arrived in four
seconds; post-request state source changed SDK(2)→UNKNOWN(0), age .027s,
connection still true until explicit disconnect; supervisor then saw zero SDK
connections. These observations distinguish (a) no Release ACK, (b) positive
source transition, and (c) successful transport cleanup. They do not establish
that UNKNOWN means no owner. Matching v0.1.0 sdk_type_cn.md lines 297–311
explicitly names 0 UNKNOWN; the API contains no NONE source. No gate was changed
by this review.

Suggested alternate evidence, if main elects to implement it, must use at least
two distinct SDK callback sequences after release request, across >=1 second,
all non-SDK, wait the full ACK budget to catch late rejection, and require
successful disconnect plus independent supervisor zero-connections observation.
A rejected ACK always fails. Stale/repeated snapshots, one transient non-SDK
sample, non-SDK before request, a return to SDK, or disconnect failure do not
qualify. UNKNOWN remains UNKNOWN, so label any alternate result honestly as
`RELEASE_ACK_MISSING_SOURCE_CHANGED_DISCONNECTED`, not acknowledged business
release or proven physical stop. Start readiness and cleanup diagnostics need
not be conflated: a missing exit ACK does not erase separately observed Take,
mode and speed readiness. Supervisor can record transport cleanup completed
with a release warning instead of fabricating ACK success.

Official v0.1.0 aarch64 library (initially downloaded to /tmp/wganavi_sdk_offline,
then moved at main request to
`runs/web_integration_20261116_132352/reference_sdk/official_librobot_sdk.so.0.1.0`;
never loaded/installed) SHA256
`34c9b1526a8c0b1f2c5391300eb1234e8bf36813491d16c9b52713e04502db54`,
size 1,582,648 bytes. It exports SDKClient::ReleaseControl and
SDKClient::Impl::ReleaseControl. Absence of an independently exported inline
virtual callback symbol cannot prove the callback parser is absent. Host
objdump does not support AArch64 disassembly; no claim about callback internals
was made. Board binary equality was not established. No device access, commands,
competing stack or own lingering process was introduced by this review.

Main verified board library SHA256 is
`d8b62d40299128dbcf6d3e544547d3b25f5cd030b8db549e34903f807cc47ef2`,
which differs from the reference. No SDK/library replacement is proposed.
Per main decision, preserve missing-ACK failure and UNKNOWN wording; do not
weaken release gate. CPP frozen at prior reviewed source identity; only this
review record and reference-file placement changed.

2026-11-16 用户更新：当前 wganavi launch 从共享速度文件传入 .5m/s 前后及侧向、.5rad/s 转向；SDK 参数硬上限同步为 .5/.5/.5，独立桥不传参时仍默认保守值。归一化映射对应 .5 前后、1.0 侧向、1/3 转向，250ms租约保持。
