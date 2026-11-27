# wganavi 工具

- `bash tools/board_up.sh` 或 `web`：电脑通过 SSH 与本地 10086 通道启动板端 Web；板端直接运行同一命令。C60120 页面先等待选择运行模式，点击启动后才拉起所选的 SLAM 与控制。PC 若连接未登记的 XG2WIFI 网络则拒绝继续，避免同 IP 操作错狗。
- `bash tools/board_up.sh diagnostic`：打开网页并在所选模式启动时录制诊断话题，仍须用户选择并启动模式；板端也可直接运行。
- `bash tools/board_up.sh sensors`：只转换前雷达和机身 IMU，输出 `/dev_lidar_cloud`、`/dev_imu`，不接管运动；已有传感器会话时拒绝重复启动。
- `bash tools/board_up.sh probe`：监督下接管、检查低速和全零命令，再尝试释放并断开。模式不合适会拒绝。仅主代理或现场明确需要时，`web_session.py --probe-only --prepare-general-mode` 可显式切通用模式；这个模式切换可能调整机身姿态。
- `source tools/go2_env.sh`：板端 ROS 2 Humble + Zenoh domain24；数值计算库单线程，减少点云处理线程竞争。`board_up.sh` 会加载项目自己的 SDK/Web 与 Leg-KILO 安装目录。
- `web_session.py`：维护控制与传感器锁、厂家互斥、监督心跳、SDK 连接身份、磁盘和 Web 健康；记录 owned launch 进程组，正常退出保留 SLAM 导出时间。持续控制会话没有任意固定到期时间。

Web 页面启动实际栈时记录原始前雷达、机身 IMU 与导航状态。默认省去重复转换点云；手动全量诊断可用新 launch 的 `bag:=diagnostic`。磁盘空闲低于 5GiB 时结束本次栈，保留证据。页面停止先由 launch 统一转发一次 SIGINT，避免重复信号打断地图导出；Ctrl+C 结束整个 Web 会话。不会因退出删除代码、地图或录包，也不会自动恢复厂家历史任务。

源代码与依赖只部署到用户项目内；板端 `install` 指向 `runs/web_build_KMQIBnaJ/install`，Leg-KILO 安装在 `runs/build_20261116/install`。构建失败和实机异常见 `docs/records/2026-11-16.md`，不要把编译成功当成动态导航精度已验证。

实时页面保留“单点导航 / 前沿探索 / 手动遥控”并列布局。点击手动页签后直接用键盘，接管先取消自动任务，松键停速且不恢复旧目标。共享 `wganavi_speeds.yaml` 为平移0.5m/s、转向0.5rad/s，SDK按相同配置执行限制；不是只改变网页滑块。失效启动锁只有在记录的进程和整个进程组均已不存在时才自动清理。

实时或导航模式下，显著路径变化（`PLAN_CHANGE`）会将前视相机最近收到的 JPEG 和对应事件信息保存到本次 `runs/<运行目录>/plan_views/`。JSON 包含图像和事件时间、接收时间以及图像状态；相机未出图或图像过旧会标记，画面仅用于事后诊断，不参与避障。该事件目前指路径偏差超过 0.15 米或首段方向变化超过 15°，不代表每一次周期重规划都会保存。
