---
name: wganavi
description: Develop, deploy, diagnose, or operate go2_v5 wganavi ROS 2 robot mapping and navigation. Covers device identity, Airy lidar and IMU, SDK ownership, supervised startup and exit, diagnostic replay, and device-specific validation.
---

# wganavi Real-Robot Mapping and Navigation

Read `.claude/skills/SKILL1.md` for work discipline and authorization. This is the current go2_v5 project, not the older Unitree Go2 v3 environment. Historical IP addresses, DDS credentials, Livox/Mid360 settings, containers, and commands must not be treated as current device settings.

## First principle: finish the user's task

- Single-Responsibility Matrix (Architectural Constraints)

Work as a practical collaborator toward the requested result. Promptly point out issues discovered along the way that may affect the goal, with evidence and possible impact. Fix direct blockers within the authorized scope; do not automatically modify other areas merely because a possible issue was noticed, and do not divert the task to unrelated findings.

## Scope and evidence

- Before executing `board_up.sh`, check for and terminate any residual processes from previous sessions to ensure only the new stack remains. Upon termination of the script, verify that all ports are released (specifically for `gzserver` and `gzclient`).Watch out for SIGINT inheritance pitfalls
- Development PC: `/home/an/go2_v5`; current board project: `/home/robot/wganavi`. The user may switch dogs while IP and SSH host keys remain the same. Confirm the Wi-Fi, target board identity, existing sessions, hardware, sensor configurations and installed SDK before changes.
- C60120 was observed on `XG2WIFI_C60120`, machine-id `5dbfb12414a3456d9014d88183e338b1`, Jetson Orin NX ARM64. C40158 is a different dog. Device values are observations, not blanket defaults.
- Runtime evidence stays on the dog, documentation and records on the PC. Do not synchronize `runs`, `docs`, `build`, `install`, generated logs, or skills; transfer only intended project source/configuration and compare hashes. Build on the target. Follow any newer user instruction that changes this scope.

## Real-robot boundaries: always apply

1. Act on the user's actual authorization; it persists within scope. Distinguish inspection, zero-speed checks, and nonzero real operation. Before hardware operation confirm the target and current conditions; retain the physical controller and emergency-stop path.
2. One owned control session per robot. Before starting, use the supported supervisor to stop authorized competing vendor sessions and their processes, request/release previous SDK ownership as applicable, and verify connections. Do not kill processes by name or guess an unknown owner.
3. Manual SDK driving does not traverse the vendor MEB collision path on C60120, as acknowledged by the user for this robot. Do not claim automatic obstacle avoidance for manual driving, or generalize the device behavior to another dog.
4. Opening the Web page waits for the user to select and start a mode; it does not automatically start realtime navigation. Do not infer permission for autonomous goals or real motion from opening a page.
5. Preserve data and unrelated user processes. Do not change another dog's network, firmware, calibration, services or files as a shortcut. The user has authorized the project startup/cleanup lifecycle within scope.
6. Separate an SDK write, an ACK, reported source, transport closure, and physical stop. If a release ACK is absent, report it; still perform bounded process and connection cleanup. Never claim unobserved control release or real-motion success.

## Select the required checks

| Task | Checks |
| --- | --- |
| Read-only diagnosis | Confirm device/run; inspect logs, data, timing and source identity; do not start control merely to obtain a monitor. |
| Source build/deploy | Confirm target and running sessions; transfer only selected source/config, verify hashes, build on target and record results. |
| Sensors / stationary check | Verify actual lidar and IMU input, rates, frames and timestamps; use a bounded owned check and confirm cleanup. |
| Mapping / navigation | Check current self geometry, timing, KILO and sensor behavior; keep offline, stationary and moving results distinct. |
| Control lifecycle | Verify competing vendor services, SDK owner, startup/exit acknowledgement, connection closure and owned processes. |

## Completion boundary

A build, published topic, open Web page or `loc_status=OK` does not prove accurate mapping, navigation or physical motion. Preserve evidence, independently check owned processes and SDK connections, and report the exact validation layer and material limitations.

## Board, DDS, and Sensors

### Target and execution location

- C60120: observed `XG2WIFI_C60120`, `robot@192.168.168.100`, Orin NX ARM64, ROS 2 Humble and Zenoh domain 24; machine-id `5dbfb12414a3456d9014d88183e338b1`. Check again before each device operation. C40158 is separate even when it uses the same IP.
- The PC and board may have different routing and dependencies. The PC entry can use a Wi-Fi-bound connection; the board runs its own source and build. A cloned SSH host key or common hostname alone does not identify a physical robot.
- The older Go2 v3 DDS, CycloneDDS, Livox and RK3588 information is not the current platform. Only investigate it when explicitly working on that hardware.

### Daily entry and lifecycle

```bash
# PC, after connecting to the intended dog:
cd /home/an/go2_v5
bash tools/board_up.sh
bash tools/board_up.sh diagnostic

# Board, no PC Web tunnel:
cd /home/robot/wganavi
bash tools/board_up.sh
bash tools/board_up.sh diagnostic
```

The page waits for the user to select a mode and click Start. `sensors` is the bounded sensor session and `probe` is a zero-speed SDK check; inspect the current scripts for their actual behavior. Keep the startup terminal open; Ctrl+C requests session cleanup. Do not auto-resume old vendor tasks.

### Source deployment and builds

- Transfer intended `src`, `drivers` and `tools` source/config only; do not copy PC builds, board builds, installs, logs, runs, docs, skills, caches, credentials, maps or old generated results unless the user explicitly changes the scope.
- Check target free space and active sessions. Verify transferred source hashes, back up overwritten project files when appropriate, and compile target artifacts on that target. Do not delete maps or runs to make space without authorization.
- Use the robot's actual SDK library and matching headers/ABI. C60120 has been seen with a 0.1 project SDK and a separately installed vendor 0.2.1 library with incompatible callback layout; do not swap them merely because names match. Source environment through the current `tools/go2_env.sh` and avoid mixed overlays.

### DDS and ROS transport

- C60120 was observed using ROS 2 Humble Zenoh domain 24. Recheck the active RMW, domain, publishers, QoS and actual samples rather than assuming old Go2 DDS setup applies.
- Isolate offline replay in a separate domain and local context, and explicitly allowlist only sensor inputs. Never replay speed, goal, SDK or task commands to an operational robot. A successful discovery or a process PID does not prove samples are valid.

### Lidar and geometry

- Observed C60120 front and rear RSAIRY host addresses were `192.168.1.102` and `192.168.2.102`; their respective neighbors were `.1.200` and `.2.200`. Confirm per robot and do not rewrite vendor configuration without task authorization.
- The front lidar raw topic is `/front_lidar`, its IMU `/front_lidar/imu`, and body IMU `/imu_driver/imu_central`. Leg-KILO consumes raw front points and converted `/dev_imu`; perception has a separate converted cloud. Preserve raw timestamps and avoid applying a transform twice.
- User-supplied C60120 self-filter width is 0.6m total, centered on the body, with a candidate mount. The self-exclusion volume can hide a real near-body obstacle; mounting axes, time offset, actual leg envelope, motion and braking remain device-specific validation items. Do not interpret a near return as definitively a leg or ground solely by its coordinates.

## Real Runs and Project Records

### Preflight

- Check machine identity, active user sessions, actual vendor process and service identities, relevant SDK connections, ROS topics and timestamps, current geometry, disk, and requested mode. Preserve the user's remote and emergency controls.
- C60120's supervisor currently knows `robot_msys_taskflow`, `robot_msys_navbridge`, `robot_msys_motion`, and `robot-alg-manager`; the actual software may change. Check the implementation and live identities rather than blindly killing or restarting services.
- Treat `robot-forward` and `robot-meb` as separate vendor functions. User-authorized startup may stop verified competing sources; do not silently resume a previous goal after the project session ends.

### Stationary runtime check

- When appropriate and authorized, use `bash tools/board_up.sh sensors` for sensor-only checks or `probe` for supervised zero-speed control checks. Keep sessions bounded, preserve logs, and verify the exact process/connection cleanup. A zero-speed test is not a walking or navigation test.
- Give KILO a currently stationary initialization when possible; do not treat previous-day conditions as a fresh observation. Avoid starting competing live SLAM sessions to debug a log.

### Readiness and continued health

- Verify actual raw lidar, body IMU, KILO odometry, expected TF, Web and control state; topic rates and `loc_status=OK` establish freshness only, not mapping accuracy. Track control loss, missing inputs, node exits, jumps and pose inconsistencies.
- On the C60120 symptom, IMU and raw-cloud alignment indicated rotation while KILO yaw was nearly stationary; removing candidate body points from KILO input recovered the recorded rotation in isolated replay. This is evidence for that recorded run, not a universal guarantee or a replacement for real-motion verification.

### Stop, save, and residue

- At task start, clean up any prior session only within user authorization: stop commands, request release, disconnect and verify owned processes before taking control. At task end, cancellation, connection loss or error, stop motion, request release, disconnect and stop the entire owned process group and helpers.
- Verify `ReleaseControl` ACK separately from successful write, state change and TCP closure. C60120 has returned no ACK in prior tests; report missing ACK and actual connection/process state rather than inventing confirmation.
- Confirm map/bag export independently of process exit and lock removal. Preserve recorded evidence. Check for session-owned Web, SDK, lidar/IMU and SLAM processes, ports and locks; do not kill unrelated user sessions.

### Builds and tests

- Use focused unit tests, source/hash checks, board-native build, isolated replay, stationary real checks and supervised motion as relevant. Document successes, failures and skipped layers; do not infer a dynamic result from compilation.
- When testing C60120 KILO self filtering, verify original point timestamps and organized data are handled correctly; compact structured arrays must preserve *all* bytes, including timestamp fields. Record the source/config version and compare with an unmodified baseline.

### Record and document adapter

- Append Chinese problem-oriented records in PC `docs/records/YYYY-MM-DD.md`: evidence, changes, results, failures, target, run path, control/release and cleanup, and unverified work. Preserve historical records rather than rewriting earlier conclusions.
- Do not sync docs to the robot or copy runs to the PC. Keep skill updates on the PC; update current README/tool guidance only for affected behavior and within user scope.

## Navigation and Engineering Contracts

### One owner per responsibility

Maintain the existing responsibility boundaries: lidar/IMU adapters, KILO pose, map and evidence generation, task coordinator, planner/follower, velocity mux, safety gate and SDK bridge. Do not introduce duplicate publishers or concurrent robot owners for convenience.

### Real navigation and safety

A user-selected point or exploration mode must use fresh pose and sensor input, the current map epoch, the existing command lease and appropriate obstacle checks. A release warning must be visible to the user; unknown state is not confirmed success. Manual SDK driving does not have automatic MEB avoidance on the observed setup.

### Task and obstacle policy

Inspect current task/coordinator code and logs when diagnosing route changes. `PLAN_CHANGE cause=scan_overlay` identifies a diagnostic category, not an object's physical identity. Do not loosen safety distances or remove points beyond the user-requested self volume merely to quiet replanning.

### Frames, time, and SLAM

Check each lidar/IMU frame, axis, timestamp semantics and candidate extrinsic on the actual dog. Compare original sensor data, frontend trajectory and raw-cloud registration; `loc_status=OK` and successful map export are not evidence of geometric accuracy. Keep offline playback limited to sensor topics and isolated from the real ROS domain.

### ROS, performance, and UI pitfalls

A node or subscription is not proof of fresh samples; inspect QoS, actual messages, latency, time order and duplicate sources. Diagnostic recording changes load and must not be mistaken for proof of a timing cause. The Web should reflect the user's chosen mode and disclose release/stop errors; a successful HTTP response alone does not prove physical control or map quality.
