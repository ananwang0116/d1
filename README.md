# wganavi / v5

机器狗的前雷达、机身 IMU、项目 Leg-KILO、导航和 Web 控制工程。C60120 的现场设置见当日记录。电脑源码 `/home/an/go2_v5`；板端工作空间 `/home/robot/wganavi`。运行使用 ROS 2 Humble + Zenoh，硬件运动经板上已有 RobotSDK。

电脑连接已适配的机器狗 Wi-Fi 后：

```bash
cd /home/an/go2_v5
bash tools/board_up.sh
```

板端直接运行：

```bash
cd /home/robot/wganavi
bash tools/board_up.sh
```

Web 地址 `http://127.0.0.1:10086/`。对 C60120，运行命令后先打开网页，在网页上选择模式并点击启动；打开网页本身不会自动启动导航。终端以中文显示进度，保持终端开启，初始化期间让机器狗静止。实时页面的“单点导航 / 前沿探索 / 手动遥控”三个页签并列；点击“手动遥控”即可通过原键盘接管，取消自动任务，松键停止且不会自动恢复原任务。当前平移上限 0.5 m/s、转向上限 0.5 rad/s；手动遥控没有自动避障，空格停速，真实急停使用遥控器。

启动会通过厂家管理接口停止 tracker/orchestrator，再按已核对身份结束速度桥和底盘 SDK 服务，确认独占后开放自己的 Web。厂家建图仍在运行时拒绝接管。退出不恢复厂家旧任务；Ctrl+C 会结束本会话的 Web、SLAM、录包和 SDK，保留地图、日志与录包。

当前使用自己的 Leg-KILO，原始 `/front_lidar` 与机身 `/dev_imu` 接入 SLAM；感知使用 `/dev_lidar_cloud`。不融合厂家里程计。1.1×0.4m 体积已用于规划与双圆碰撞；传感器外参、0.5m 高度和制动参数仍为现场实验候选，动态精度待验证。

实机已验证 TakeControl、通用模式切换、低速档及实时 SLAM/Web 输出。当前板库的 ReleaseControl ACK 在检查中未返回，虽然控制来源变 UNKNOWN 且断开后连接消失，程序仍记录释放确认失败，不冒称已收到 ACK；异常重启原因也尚未查明。详见当日联调记录。

C60120 的正常启动与 diagnostic 录包均按用户提供的腿展开总宽 0.6 m 过滤自体点云；机身左右 0.30–0.38 m 的侧边范围，障碍扫描和 KILO 分别对各自输入中 6 cm 邻域少于 3 点的回波做稀疏过滤。两路输入点密度不同；真实细小近障碍也可能被过滤，动态效果尚待验证。 C60120 障碍和地图扫描按候选地面高度使用 0.7 m 上限（障碍扫描下限 0.05 m 并随距离略增）；高于该高度不作为扫描障碍，未知区域仍不会自动变成可通行。

其他入口：`bash tools/board_up.sh diagnostic` 启用更完整录包；`bash tools/board_up.sh sensors` 只检查传感器；`bash tools/board_up.sh probe` 做全零速度 SDK 检查，不自动切换模式。环境脚本位于 `tools/go2_env.sh`。`docs` 内旧 Go2/Mid360/RK3588 部署命令仅作历史记录，当前启动文件为 `wganavi.launch.py`。
