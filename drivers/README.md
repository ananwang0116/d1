# 智元板端 v5 适配（开发中）

该目录为当前设备准备。实际运行入口为 `tools/board_up.sh`，使用项目 Leg-KILO 和 `src/wganavi_sdk` 控制桥；旧宇树和 Mid360 入口不适用。

## 前雷达

`front_lidar/front_cloud.py` 订阅现有 `/front_lidar`，拒绝非 `rslidar_head`；转换现有现场配置的点云轴：前 = 原 z、左 = 原 y、上 = -原 x，并加 0.5 m 高度。输出到项目设备层话题 `/dev_lidar_cloud`，坐标系 `v5_front_ground` 的原点是雷达正下方假定地面点，不是机器人 base。保留原始 stamp、字段及逐点 timestamp；未确认 IMU 与点云的旋转及时间语义，当前不用于真机 SLAM，不发送 TF。雷达水平偏移、站姿变化、地形和前向盲区尚待核实。

板上已安装 ROS Humble、rclpy、numpy、rmw_zenoh_cpp 和 rslidar_sdk；复用现有驱动，不启动第二个驱动。调试时在独立 ROS 环境中设置 `ROS_DOMAIN_ID=24` 和 `RMW_IMPLEMENTATION=rmw_zenoh_cpp`。运行本节点将发布隔离话题，不会影响原雷达话题。

## RobotSDK

`robotsdk/include/robot_sdk` 为板上已装 SDK 的头文件副本，`robotsdk/src/v5_sdk.hpp` 是 SDKClient 直接调用的低层封装；编译链接板上已安装的 `librobot_sdk`，无需另装驱动。`move` 参数是 SDK 归一化值而非 m/s。封装不会自动请求控制权，不是完整键盘控制器，尚无控制仲裁、指令看门狗、联锁和实机验证；不得用于真机运动。旧项目 launch、SDK 桥、运动参数均不可直接在本狗使用。

### 接管和退出状态机

当前实际桥为 `src/wganavi_sdk`：已在板端验证接管确认、通用模式、低速档及实时数据，按共享配置接收物理速度并换算为 SDK 归一化比例。当前指令上限为平移0.5m/s、转向0.5rad/s，实体比例和动态精度尚未实测。启动监督会核实并停止授权的厂家控制源；APP持权、急停或状态不明时拒绝驱动。当前板库释放ACK曾缺失，程序保留诊断而不冒称已确认释放；异常断电或失联的物理停止仍不能仅凭进程退出证明。

## 项目话题命名

厂家输入 `/imu_driver/imu_central` → 项目内部 `/dev_imu`，厂家输入 `/front_lidar` → 项目内部 `/dev_lidar_cloud`。传感器检查使用这些项目内部名称，启动前检查已有发布者。静止录包的离线 LIO 回放已有输出，但尚未完成可信外参、动态建图和真机 SLAM 验证。机身 IMU 实测约 200 Hz，按板端 RTK 参数换算 SI 与旋转到 FLU，原姿态标记不可用，旋转和位置需复核。
