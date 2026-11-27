#include "interface/ros2/ros_interface.h"

#include <functional>
#include <iomanip>
#include <utility>

#include "common/timer_utils.hpp"
#include "common/yaml_helper.hpp"
#include "core/slam/backend/backend.h"
#include "core/slam/frontend/KILO.h"
#include "preprocess/lidar_processing.h"
#include "viewer/viewer_slam_interface.h"

namespace legkilo {

namespace {
const bool time_list(PointType& x, PointType& y) { return (x.curvature < y.curvature); }

std::shared_ptr<rclcpp::Node> createSubscriptionNode(const std::shared_ptr<rclcpp::Node>& parent,
                                                     const std::string& node_name) {
    rclcpp::NodeOptions options;
    options.context(parent->get_node_base_interface()->get_context());
    options.use_global_arguments(false);
    options.enable_rosout(false);
    return std::make_shared<rclcpp::Node>(node_name, parent->get_namespace(), options);
}

// go2_bridge publishes lidar/IMU with sensor QoS (Best Effort); a Reliable subscriber would never match it.
// A Best Effort subscriber also accepts Reliable publishers, so this works with both.
rclcpp::QoS createReliableSubscriptionQos(const size_t depth) {
    auto qos = rclcpp::QoS(rclcpp::KeepLast(depth));
    qos.best_effort();
    qos.durability_volatile();
    return qos;
}
}  // namespace

RosInterface::RosInterface(const std::shared_ptr<rclcpp::Node>& node, ViewerSlamInterface* viewer_interface)
    : node_(node), viewer_interface_(viewer_interface) {
    LOG(INFO) << "Ros2 Interface is being Constructed";
    tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*node_);
}

RosInterface::~RosInterface() {
    LOG(INFO) << "Ros2 Interface is being Destructed";
    this->stop();
}

bool RosInterface::initParamAndReset(const std::string& config_file) {
    YamlHelper yaml_helper(config_file);

    options::FLAG_EXIT.store(false);

    options::kLidarTopic = yaml_helper.get<std::string>("lidar_topic");
    options::kSensorType = common::parseSensorType(yaml_helper.get<std::string>("sensor_type"));
    options::kRedundancy = yaml_helper.get<bool>("redundancy", false);
    lidar_time_offset_ = yaml_helper.get<double>("lidar_time_offset", 0.0);
    if (options::useImu()) { options::kImuTopic = yaml_helper.get<std::string>("imu_topic"); }
    if (options::useKinematics()) { options::kKinematicTopic = yaml_helper.get<std::string>("kinematic_topic"); }

    kilo_ = std::make_unique<KILO>(config_file);

    backend_ = std::make_unique<Backend>(config_file);
    backend_->setViewerInterface(viewer_interface_);
    backend_->start();

    LidarProcessing::Config lidar_process_config;
    lidar_process_config.min_range_ = yaml_helper.get<float>("min_range", 0.1f);
    lidar_process_config.max_range_ = yaml_helper.get<float>("max_range", 100.0f);
    lidar_process_config.filter_num_ = yaml_helper.get<int>("filter_num", 1);
    lidar_process_config.time_scale_ = yaml_helper.get<double>("time_scale");
    lidar_process_config.lidar_type_ = static_cast<common::LidarType>(yaml_helper.get<int>("lidar_type"));
    auto& self = lidar_process_config.airy_self_filter_;
    self.enabled = yaml_helper.get<bool>("airy_self_filter_enabled", false);
    if (self.enabled) {
        self.front_x = yaml_helper.get<double>("airy_self_filter_front_x_m");
        self.front_y = yaml_helper.get<double>("airy_self_filter_front_y_m");
        self.lidar_height = yaml_helper.get<double>("airy_self_filter_lidar_height_m");
        self.half_length = yaml_helper.get<double>("airy_self_filter_half_length_m");
        self.half_width = yaml_helper.get<double>("airy_self_filter_half_width_m");
        self.min_z = yaml_helper.get<double>("airy_self_filter_min_z_m");
        self.max_z = yaml_helper.get<double>("airy_self_filter_max_z_m");
        self.sparse_extra_width = yaml_helper.get<double>("airy_self_filter_sparse_extra_width_m", 0.0);
        if (lidar_process_config.lidar_type_ != common::LidarType::HESAI ||
            !std::isfinite(self.front_x) || !std::isfinite(self.front_y) ||
            !std::isfinite(self.lidar_height) || !std::isfinite(self.half_length) ||
            !std::isfinite(self.half_width) || !std::isfinite(self.sparse_extra_width) || self.sparse_extra_width < 0 || self.sparse_extra_width > 0.08 || !std::isfinite(self.min_z) || !std::isfinite(self.max_z) ||
            self.half_length <= 0 || self.half_width <= 0 || self.min_z >= self.max_z)
            throw std::runtime_error("invalid Airy self-filter geometry");
    }
    lidar_processing_ = std::make_unique<LidarProcessing>(lidar_process_config);

    pub_joint_tf_enable_ = options::useKinematics() ? yaml_helper.get<bool>("pub_joint_tf_enable", false) : false;
    return true;
}

void RosInterface::createPublishers() {
    const auto state_qos = rclcpp::QoS(rclcpp::KeepLast(100));
    const auto cloud_qos = rclcpp::QoS(rclcpp::KeepLast(10));

    pub_odom_world_ = node_->create_publisher<ros_compat::OdometryMsg>("/kilo_odom", state_qos);
    pub_path_ = node_->create_publisher<ros_compat::PathMsg>("/kilo_path", state_qos);
    pub_pointcloud_world_ = node_->create_publisher<ros_compat::PointCloud2Msg>("/kilo_cloud_world", cloud_qos);
    pub_pointcloud_body_ = node_->create_publisher<ros_compat::PointCloud2Msg>("/kilo_cloud_body", cloud_qos);
    if (pub_joint_tf_enable_) {
        pub_joint_state_ = node_->create_publisher<ros_compat::JointStateMsg>("/joint_states", state_qos);
    }
}

void RosInterface::subscribeLidar() {
    using std::placeholders::_1;
    lidar_node_ = createSubscriptionNode(node_, std::string(node_->get_name()) + "_lidar_sub");
    lidar_executor_ = std::make_shared<rclcpp::executors::SingleThreadedExecutor>();
    const auto lidar_qos = createReliableSubscriptionQos(100);
    if (lidar_processing_->getLidarType() == common::LidarType::LIVOX)
        throw std::runtime_error("Livox input is not supported in wganavi");
    sub_lidar_raw_ = lidar_node_->create_subscription<ros_compat::PointCloud2Msg>(
        options::kLidarTopic, lidar_qos, std::bind(&RosInterface::lidarCallBack, this, _1));
    lidar_executor_->add_node(lidar_node_);
    lidar_thread_ = std::make_unique<std::thread>(&RosInterface::lidarLoop, this);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

void RosInterface::subscribeImu() {
    if (!options::useImu()) return;

    using std::placeholders::_1;
    imu_node_ = createSubscriptionNode(node_, std::string(node_->get_name()) + "_imu_sub");
    imu_executor_ = std::make_shared<rclcpp::executors::SingleThreadedExecutor>();
    const auto imu_qos = createReliableSubscriptionQos(2048);
    sub_imu_raw_ = imu_node_->create_subscription<ros_compat::ImuMsg>(options::kImuTopic, imu_qos,
                                                                      std::bind(&RosInterface::imuCallBack, this, _1));
    imu_executor_->add_node(imu_node_);
    imu_thread_ = std::make_unique<std::thread>(&RosInterface::imuLoop, this);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

void RosInterface::lidarLoop() {
    LOG(INFO) << "Lidar Loop Begin";
    if (lidar_executor_) { lidar_executor_->spin(); }
}

void RosInterface::imuLoop() {
    LOG(INFO) << "IMU Loop Begin";
    if (imu_executor_) { imu_executor_->spin(); }
}

void RosInterface::init(const std::string& config_file) {
    this->initParamAndReset(config_file);
    this->createPublishers();
    this->subscribeLidar();
    this->subscribeImu();
}

void RosInterface::stop() {
    options::FLAG_EXIT.store(true);
    this->stopSlam();
}

void RosInterface::stopSlam() {
    if (slam_stopped_.exchange(true, std::memory_order_acq_rel)) return;

    sub_lidar_raw_.reset();
    sub_imu_raw_.reset();

    if (lidar_executor_) { lidar_executor_->cancel(); }
    if (imu_executor_) { imu_executor_->cancel(); }

    if (lidar_thread_ && lidar_thread_->joinable()) {
        lidar_thread_->join();
        LOG(INFO) << "Lidar thread stopped";
    }
    if (imu_thread_ && imu_thread_->joinable()) {
        imu_thread_->join();
        LOG(INFO) << "IMU thread stopped";
    }
    if (lidar_executor_ && lidar_node_) { lidar_executor_->remove_node(lidar_node_); }
    if (imu_executor_ && imu_node_) { imu_executor_->remove_node(imu_node_); }

    lidar_executor_.reset();
    imu_executor_.reset();
    lidar_node_.reset();
    imu_node_.reset();

    if (backend_) {
        backend_->stop();
        LOG(INFO) << "Backend stopped";
    }
}

void RosInterface::lidarCallBack(ros_compat::PointCloud2MsgConstPtr msg) {
    const double scan_time = ros_compat::toSec(msg->header.stamp);
    common::LidarScan lidar_scan;

    Timer::measure("Lidar Processing", [&, this]() { lidar_processing_->processing(msg, lidar_scan); });
    // Shift the whole scan on the IMU clock (point times are relative to the scan start, so only begin/end move).
    lidar_scan.lidar_begin_time_ += lidar_time_offset_;
    lidar_scan.lidar_end_time_ += lidar_time_offset_;

    std::lock_guard<std::mutex> lock(mutex_);
    static double last_scan_time = scan_time;
    if (scan_time < last_scan_time) {
        LOG(WARNING) << "Time inconsistency detected in Lidar data stream";
        lidar_cache_.clear();
    }

    lidar_cache_.push_back(std::move(lidar_scan));
    last_scan_time = scan_time;
}

void RosInterface::imuCallBack(ros_compat::ImuMsgConstPtr msg) {
    static ros_compat::ImuMsg last_imu_msg;
    ros_compat::ImuMsgPtr imu_msg(new ros_compat::ImuMsg(*msg));

    if (options::kRedundancy) {
        if (imu_msg->linear_acceleration.z == last_imu_msg.linear_acceleration.z &&
            imu_msg->angular_velocity.z == last_imu_msg.angular_velocity.z) {
            last_imu_msg = *imu_msg;
            return;
        }
    }

    const double timestamp = ros_compat::toSec(imu_msg->header.stamp);
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (timestamp < last_timestamp_imu_) {
            LOG(WARNING) << "Time inconsistency detected in Imu data stream";
            imu_cache_.clear();
        }

        imu_cache_.push_back(imu_msg);
        last_imu_msg = *imu_msg;
        last_timestamp_imu_ = timestamp;
    }
}

bool RosInterface::syncPackage() {
    static bool lidar_push_ = false;

    std::lock_guard<std::mutex> lk(mutex_);

    if (options::useLidarOnly()) {
        if (lidar_cache_.empty()) return false;

        measure_.lidar_scan_ = lidar_cache_.front();
        measure_.imus_.clear();
        measure_.kin_imus_.clear();
        lidar_end_time_ = measure_.lidar_scan_.lidar_end_time_;
        lidar_push_ = false;
        lidar_cache_.pop_front();
        return true;
    }

    if (options::useImu()) {
        if (lidar_cache_.empty() || imu_cache_.empty()) return false;

        if (!lidar_push_) {
            measure_.lidar_scan_ = lidar_cache_.front();
            lidar_end_time_ = measure_.lidar_scan_.lidar_end_time_;
            lidar_push_ = true;
        }

        if (last_timestamp_imu_ < lidar_end_time_) { return false; }

        double imu_time = ros_compat::toSec(imu_cache_.front()->header.stamp);
        measure_.imus_.clear();
        measure_.kin_imus_.clear();
        while ((!imu_cache_.empty()) && (imu_time < lidar_end_time_)) {
            imu_time = ros_compat::toSec(imu_cache_.front()->header.stamp);
            if (imu_time > lidar_end_time_) break;
            measure_.imus_.push_back(imu_cache_.front());
            imu_cache_.pop_front();
        }

        lidar_cache_.pop_front();
        lidar_push_ = false;
        return true;
    }

    if (options::useKinematics()) {
        if (lidar_cache_.empty() || kin_imu_cache_.empty()) return false;

        if (!lidar_push_) {
            measure_.lidar_scan_ = lidar_cache_.front();
            lidar_end_time_ = measure_.lidar_scan_.lidar_end_time_;
            lidar_push_ = true;
        }

        if (last_timestamp_kin_imu_ < lidar_end_time_) { return false; }

        double kin_imu_time = kin_imu_cache_.front().time_stamp_;
        measure_.imus_.clear();
        measure_.kin_imus_.clear();
        while ((!kin_imu_cache_.empty()) && (kin_imu_time < lidar_end_time_)) {
            kin_imu_time = kin_imu_cache_.front().time_stamp_;
            if (kin_imu_time > lidar_end_time_) break;
            measure_.kin_imus_.push_back(kin_imu_cache_.front());
            kin_imu_cache_.pop_front();
        }

        lidar_cache_.pop_front();
        lidar_push_ = false;
        return true;
    }

    throw std::runtime_error("Error sync package");
}

void RosInterface::publishOdomTFPath(const double end_time, const Eigen::Vector3d& pos, const Eigen::Matrix3d& rot) {
    ros_compat::OdometryMsg odom_world;
    odom_world.header.stamp = ros_compat::fromSec(end_time);
    odom_world.header.frame_id = "kilo_world";
    odom_world.child_frame_id = "kilo_base";
    odom_world.pose.pose.position.x = pos(0);
    odom_world.pose.pose.position.y = pos(1);
    odom_world.pose.pose.position.z = pos(2);
    Eigen::Quaterniond q_eigen(rot);
    odom_world.pose.pose.orientation.w = q_eigen.w();
    odom_world.pose.pose.orientation.x = q_eigen.x();
    odom_world.pose.pose.orientation.y = q_eigen.y();
    odom_world.pose.pose.orientation.z = q_eigen.z();
    pub_odom_world_->publish(odom_world);

    ros_compat::TransformStampedMsg transform;
    transform.header.stamp = odom_world.header.stamp;
    transform.header.frame_id = "kilo_world";
    transform.child_frame_id = "kilo_base";
    transform.transform.translation.x = pos(0);
    transform.transform.translation.y = pos(1);
    transform.transform.translation.z = pos(2);
    transform.transform.rotation.w = q_eigen.w();
    transform.transform.rotation.x = q_eigen.x();
    transform.transform.rotation.y = q_eigen.y();
    transform.transform.rotation.z = q_eigen.z();
    tf_broadcaster_->sendTransform(transform);

    ros_compat::PoseStampedMsg pose_path;
    pose_path.header.stamp = odom_world.header.stamp;
    pose_path.header.frame_id = "kilo_world";
    pose_path.pose = odom_world.pose.pose;
    path_world_.poses.push_back(pose_path);
    path_world_.header.stamp = odom_world.header.stamp;
    path_world_.header.frame_id = "kilo_world";
    pub_path_->publish(path_world_);
}

void RosInterface::publishPointcloudWorld(const double end_time, const CloudPtr& cloud_world) {
    if (!cloud_world) return;
    ros_compat::PointCloud2Msg pcl_msg;
    pcl::toROSMsg(*cloud_world, pcl_msg);
    pcl_msg.header.stamp = ros_compat::fromSec(end_time);
    pcl_msg.header.frame_id = "kilo_world";
    pub_pointcloud_world_->publish(pcl_msg);
}

void RosInterface::run() {
    if (slam_stopped_.load(std::memory_order_acquire)) return;
    if (!this->syncPackage()) return;

    ProcessResult process_result = kilo_->process(measure_);
    LOG_EVERY_N(INFO, 20) << process_result;
    if (!process_result.valid) return;

    const double end_time = measure_.lidar_scan_.lidar_end_time_;
    backend_->addFrame(process_result.cloud_body, makeIsometry3d(kilo_->getRotImu(), kilo_->getPosImu()), end_time,
                       process_result.match_types);
    CloudPtr cloud_world = process_result.cloud_world;

    this->publishOdomTFPath(end_time, kilo_->getPosImu(), kilo_->getRotImu());
    this->publishPointcloudWorld(end_time, cloud_world);
}

}  // namespace legkilo
