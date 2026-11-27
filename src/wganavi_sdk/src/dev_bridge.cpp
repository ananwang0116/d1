#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <limits>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <csignal>
#include <sys/prctl.h>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "go2_msgs/msg/dev_state.hpp"
#include "std_srvs/srv/trigger.hpp"
#include "robot_sdk/sdk_client.hpp"
#if __has_include("robot_sdk/follow_mode.hpp")
#define WGANAVI_SDK_021 1
#else
#define WGANAVI_SDK_021 0
#endif
#include "wganavi_sdk/policy.hpp"
#include "wganavi_sdk/supervision.hpp"
using namespace std::chrono_literals;
namespace wganavi {
struct State : robot_sdk::IDataCallback, robot_sdk::IControlCallback {
  std::mutex mutex;
  robot_sdk::RobotState data{};
  double stamp=-1;
  std::atomic<int> take{-1},release{-1},speed{-1},mode_ack{-1};
  uint32_t take_code=UINT32_MAX,release_code=UINT32_MAX;
  std::string take_reason,release_reason;
  std::atomic<bool> lost{false},fault{false},io_error{false};
  void OnRobotStateData(const robot_sdk::RobotState& s) override {std::lock_guard<std::mutex> lock(mutex);data=s;stamp=steady_s();}
  void OnFaultData(const robot_sdk::FaultDatas& f) override {if(!f.empty())fault=true;}
  void OnControlLost(const robot_sdk::ControlLostInfo&) override {lost=true;}
  void OnTakeControlAck(const robot_sdk::TakeControlAck& a) override {std::lock_guard<std::mutex> lock(mutex);take_code=a.error_code;take_reason=a.reason;take=a.error_code==0?0:1;}
  void OnReleaseControlAck(const robot_sdk::ReleaseControlAck& a) override {std::lock_guard<std::mutex> lock(mutex);release_code=a.error_code;release_reason=a.reason;release=a.error_code==0?0:1;}
  void OnSpeed(int s) override {speed=s;}
#if !WGANAVI_SDK_021
  void OnMode(int m) override {mode_ack=m;}
#endif
  std::pair<robot_sdk::RobotState,double> snapshot() {std::lock_guard<std::mutex> lock(mutex);return {data,stamp<0?std::numeric_limits<double>::infinity():steady_s()-stamp};}
  void log_ack(bool releasing) {std::lock_guard<std::mutex> lock(mutex);std::cerr<<(releasing?"ReleaseControl":"TakeControl")<<" ACK received="<<((releasing?release.load():take.load())!=-1)<<" error_code="<<(releasing?release_code:take_code)<<" reason="<<(releasing?release_reason:take_reason)<<"\n";}
  bool healthy(bool require_low=true,bool require_general=true) {
    auto [s,age]=snapshot();
    return age<2.5&&!lost&&!fault&&!io_error&&
      s.control_source==robot_sdk::CtrlSource::CTRL_SOURCE_SDK&&
      s.hardware_emergency_status==robot_sdk::EmergencyStatus::EMERGENCY_STATUS_RECOVER&&
      s.software_emergency_status==robot_sdk::EmergencyStatus::EMERGENCY_STATUS_RECOVER&&
#if !WGANAVI_SDK_021
      (!require_general||s.sport_mode==robot_sdk::SportMode::SPORT_MODE_GENERAL)&&
#endif
      s.head_direction==robot_sdk::HeadDirection::HEAD_DIRECTION_HEAD&&
      (!require_low||s.speed_level==robot_sdk::SpeedLevel::SPEED_LEVEL_SLOW);
  }
};
class Bridge : public rclcpp::Node {
  std::shared_ptr<State> state_=std::make_shared<State>();
  std::unique_ptr<robot_sdk::SDKClient> sdk_;
  rclcpp::Publisher<go2_msgs::msg::DevState>::SharedPtr publisher_;
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr command_sub_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr stop_srv_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::thread worker_;
  std::mutex command_mutex_,reason_mutex_;
  Command command_{};double command_stamp_=-1;
  std::string reason_="starting";
  std::atomic<bool> stop_{false},ready_{false},done_{false};
  std::atomic<int> result_{1};
  bool inert_=false,prepare_general_=false;
  std::string host_,port_;
  double probe_s_=0,max_x_=.1,max_y_=.1,max_yaw_=.2,lease_s_=.25;
  void reason(std::string r) {std::lock_guard<std::mutex> lock(reason_mutex_);reason_=std::move(r);}
  template<class Predicate> bool wait_for(Predicate pred,double seconds) {
    const double end=steady_s()+seconds;
    while(!stop_&&rclcpp::ok()&&steady_s()<end&&sdk_->IsConnected()&&supervisor_ok()&&!state_->io_error&&!state_->lost&&!state_->fault) {
      if(pred())return true;std::this_thread::sleep_for(20ms);
    }
    return false;
  }
  bool owns() {return sdk_->IsConnected()&&!state_->lost&&state_->snapshot().first.control_source==robot_sdk::CtrlSource::CTRL_SOURCE_SDK;}
  void work() {
    bool connected=false,take_sent=false,acquired=false;
    try {
      if(!supervisor_ok())throw std::runtime_error("supervisor evidence absent or stale");
      auto ec=sdk_->Connect(host_,port_,true);
      if(ec)throw std::runtime_error("connect: "+ec.message());connected=true;
      if(!wait_for([this]{return state_->snapshot().second<2.5;},4))throw std::runtime_error("no fresh robot state");
      {auto s=state_->snapshot().first;
#if WGANAVI_SDK_021
      RCLCPP_INFO(get_logger(),"SDK initial state: source=%d hw_estop=%d sw_estop=%d head=%d speed=%d motion=%d",static_cast<int>(s.control_source),static_cast<int>(s.hardware_emergency_status),static_cast<int>(s.software_emergency_status),static_cast<int>(s.head_direction),static_cast<int>(s.speed_level),static_cast<int>(s.motion_status));
#else
      RCLCPP_INFO(get_logger(),"SDK initial state: source=%d hw_estop=%d sw_estop=%d sport=%d head=%d speed=%d motion=%d",static_cast<int>(s.control_source),static_cast<int>(s.hardware_emergency_status),static_cast<int>(s.software_emergency_status),static_cast<int>(s.sport_mode),static_cast<int>(s.head_direction),static_cast<int>(s.speed_level),static_cast<int>(s.motion_status));
#endif
      }
      if(state_->snapshot().first.control_source==robot_sdk::CtrlSource::CTRL_SOURCE_APP)throw std::runtime_error("APP holds control; takeover refused");
      if(stop_||!supervisor_ok())throw std::runtime_error("startup cancelled");
      ec=sdk_->TakeControl(0);take_sent=true;
      const bool take_received=!ec&&wait_for([this]{return state_->take.load()!=-1;},4);
      state_->log_ack(false);
      if(ec||!take_received||state_->take!=0)throw std::runtime_error("takeover ACK absent or rejected");
      acquired=true;
      if(!wait_for([this]{return state_->healthy(false,!prepare_general_);},4))throw std::runtime_error("ownership/e-stop/general-mode/head direction not confirmed");
#if !WGANAVI_SDK_021
      if(prepare_general_ && state_->snapshot().first.sport_mode!=robot_sdk::SportMode::SPORT_MODE_GENERAL) {
        RCLCPP_WARN(get_logger(),"Explicit mode preparation: SetMode(1) GENERAL; stance adjustment is possible even at zero velocity");
        const double mode_request=steady_s();ec=sdk_->SetMode(1,300);
        const bool confirmed=!ec&&wait_for([this,mode_request]{auto s=state_->snapshot();return state_->mode_ack==1&&s.second<steady_s()-mode_request&&state_->healthy(false);},4);
        auto [s,age]=state_->snapshot();RCLCPP_INFO(get_logger(),"GENERAL preparation: ack=%d state_mode=%d age=%.3f write_error=%s",state_->mode_ack.load(),static_cast<int>(s.sport_mode),age,ec.message().c_str());
        if(!confirmed)throw std::runtime_error("GENERAL mode ACK and post-request state not confirmed");
      }
#endif
      // Callbacks run on SDK I/O threads: all writes and waits are on this worker.
      const double speed_request=steady_s();ec=sdk_->SetSpeed(1,300);
      if(ec||!wait_for([this,speed_request]{auto s=state_->snapshot();return state_->speed==1&&s.second<steady_s()-speed_request&&state_->healthy();},4))
        throw std::runtime_error("LOW speed ACK and post-request state not confirmed");
      {std::lock_guard<std::mutex> lock(command_mutex_);command_={};command_stamp_=-1;}
      ready_=true;reason("");RCLCPP_INFO(get_logger(),"READY: SDK LOW confirmed; lease %.3fs, limits %.2f/%.2f m/s %.2f rad/s; stationary probe %.1fs",lease_s_,max_x_,max_y_,max_yaw_,probe_s_);
      const double run_start=steady_s();
      while(!stop_&&rclcpp::ok()) {
        if(probe_s_>0 && steady_s()-run_start>=probe_s_)break;
        if(!supervisor_ok()||!sdk_->IsConnected()||!state_->healthy())throw std::runtime_error("supervisor, connection, control, state, speed or fault check failed");
        Command c;{std::lock_guard<std::mutex> lock(command_mutex_);c=probe_s_>0 || steady_s()-command_stamp_>=lease_s_ ? Command{} : leased(command_,steady_s()-command_stamp_);}
        // ROS spin never waits for network writes. Each SDK write has 150ms budget.
        ec=sdk_->Move(c.left,c.forward,c.yaw,150);
        if(ec)throw std::runtime_error("Move write: "+ec.message());
        std::this_thread::sleep_for(50ms);
      }
      result_=0;reason("stopped");
    }catch(const std::exception& e) {reason(e.what());RCLCPP_ERROR(get_logger(),"%s",e.what());result_=1;}
    ready_=false;
    // Never send a stop to a new owner. A write result is not proof of zero speed.
    if(connected&&acquired&&owns()) {
      auto ec=sdk_->Move(0,0,0,300);
      if(ec) {result_=1;RCLCPP_ERROR(get_logger(),"Final stop write failed: %s",ec.message().c_str());}
      ec=sdk_->ReleaseControl(0);
      const double deadline=steady_s()+4.;bool released=false;
      while(!ec&&sdk_->IsConnected()&&steady_s()<deadline) {
        auto [s,age]=state_->snapshot();
        if(state_->release==0 && age<2.5 && s.control_source!=robot_sdk::CtrlSource::CTRL_SOURCE_SDK) {released=true;break;}
        if(state_->release==1)break;
        std::this_thread::sleep_for(20ms);
      }
      state_->log_ack(true);
      {auto [s,age]=state_->snapshot();RCLCPP_INFO(get_logger(),"Post-release state: age=%.3f source=%d sdk_connected=%d control_lost=%d write_error=%s",age,static_cast<int>(s.control_source),sdk_->IsConnected(),state_->lost.load(),ec.message().c_str());}
      if(released)RCLCPP_INFO(get_logger(),"RELEASE_SUCCESS: ACK and non-SDK state confirmed");
      if(!released) {result_=1;RCLCPP_ERROR(get_logger(),"Release ACK/state not confirmed; external ownership check required");}
    }else if(take_sent) {result_=1;RCLCPP_ERROR(get_logger(),"Ownership or connection lost: stop/release unconfirmed");}
    if(connected) {auto ec=sdk_->Disconnect(true);if(ec)result_=1;}
    done_=true;
  }
  void publish() {
    auto [s,age]=state_->snapshot();go2_msgs::msg::DevState msg;
    msg.header.stamp=now();msg.header.frame_id="base_link";msg.state_age_s=age;
    msg.fault=!ready_||!state_->healthy();msg.error_code=msg.fault?-1:0;
    {std::lock_guard<std::mutex> lock(reason_mutex_);msg.fault_reason=reason_;}
    if(msg.fault&&msg.fault_reason.empty())msg.fault_reason="SDK health interlock";
    const double nan=std::numeric_limits<double>::quiet_NaN();
    msg.battery_v=s.battery.present1?s.battery.voltage1:(s.battery.present2?s.battery.voltage2:nan);
    msg.max_motor_temp_c=nan;for(const auto& item:s.joint_temps)if(std::isfinite(item.second)&&(std::isnan(msg.max_motor_temp_c)||item.second>msg.max_motor_temp_c))msg.max_motor_temp_c=item.second;
    // SDK lacks documented pose, height, gait/force in this subscribed state.
    // Never inject SDK pose as a navigation/localisation source.
#if WGANAVI_SDK_021
    msg.mode=static_cast<uint8_t>(s.motion_status);msg.gait_type=255;
#else
    msg.mode=static_cast<uint8_t>(s.sport_mode);msg.gait_type=255;
#endif
    msg.body_height_m=nan;msg.position_m.fill(nan);msg.foot_force.fill(nan);
    msg.roll_rad=msg.pitch_rad=msg.yaw_rad=nan;
    msg.velocity_mps={s.speed.line,s.speed.translation,nan};msg.yaw_speed_radps=s.speed.angle;
    if(!std::isfinite(age)){msg.velocity_mps.fill(nan);msg.yaw_speed_radps=nan;}
    publisher_->publish(msg);
  }
public:
  Bridge():Node("dev_bridge") {
    const bool enabled=declare_parameter<bool>("enable_hardware",false);
    const bool motion=declare_parameter<bool>("enable_motion",false);
    probe_s_=declare_parameter<double>("stationary_probe_s",0.);
    prepare_general_=declare_parameter<bool>("prepare_general_mode",false);
    max_x_=declare_parameter<double>("max_vx_mps",.1);max_y_=declare_parameter<double>("max_vy_mps",.1);max_yaw_=declare_parameter<double>("max_wz_radps",.2);lease_s_=declare_parameter<double>("cmd_timeout_s",.25);
    if(!std::isfinite(probe_s_)||probe_s_<0||probe_s_>60||!std::isfinite(max_x_)||!std::isfinite(max_y_)||!std::isfinite(max_yaw_)||max_x_<=0||max_x_>.5||max_y_<=0||max_y_>.5||max_yaw_<=0||max_yaw_>.5||!std::isfinite(lease_s_)||lease_s_<=0||lease_s_>.3)throw std::runtime_error("invalid probe/speed limits/lease");
    host_=declare_parameter<std::string>("sdk_host","192.168.168.168");port_=declare_parameter<std::string>("sdk_port","8081");
    if(!enabled||(!motion&&probe_s_==0)) {
      inert_=true;reason("hardware disabled: no SDK connection or control");
      publisher_=create_publisher<go2_msgs::msg::DevState>("/dev_state",rclcpp::QoS(10).reliable());
      stop_srv_=create_service<std_srvs::srv::Trigger>("/dev_stop",[this](const std::shared_ptr<std_srvs::srv::Trigger::Request>,std::shared_ptr<std_srvs::srv::Trigger::Response> r){request_stop();r->success=true;r->message="Disabled bridge exiting; no hardware connection existed.";});
      timer_=create_wall_timer(50ms,[this]{publish();});
      RCLCPP_INFO(get_logger(),"Hardware disabled: state-only inert bridge; no SDK client created");return;
    }
    if(!supervisor_ok())throw std::runtime_error("Hardware disabled: live exclusive supervisor required");
    if(prctl(PR_SET_PDEATHSIG,SIGTERM)!=0||!supervisor_ok())throw std::runtime_error("cannot bind supervisor lifecycle");
    robot_sdk::ConnectionConfig config;config.auto_reconnect=false;config.connect_timeout_ms=4000;
    auto state=state_;sdk_=std::make_unique<robot_sdk::SDKClient>([state](const std::error_code&){state->io_error=true;},config,robot_sdk::TransportProtocol::WebSocket);
    sdk_->SetDataCallback(state_);sdk_->SetControlCallback(state_);
    publisher_=create_publisher<go2_msgs::msg::DevState>("/dev_state",rclcpp::QoS(10).reliable());
    if(probe_s_==0)command_sub_=create_subscription<geometry_msgs::msg::Twist>("/safe_cmd_vel",rclcpp::QoS(10).reliable(),[this](geometry_msgs::msg::Twist::ConstSharedPtr m){
      try{auto c=normalized({m->linear.x,m->linear.y,m->angular.z});
        c.forward=std::clamp(c.forward,-max_x_,max_x_);c.left=std::clamp(c.left,-max_y_/.5,max_y_/.5);c.yaw=std::clamp(c.yaw,-max_yaw_/1.5,max_yaw_/1.5);std::lock_guard<std::mutex> lock(command_mutex_);command_=c;command_stamp_=steady_s();}
      catch(const std::exception&){reason("nonfinite command");stop_=true;}
    });
    stop_srv_=create_service<std_srvs::srv::Trigger>("/dev_stop",[this](const std::shared_ptr<std_srvs::srv::Trigger::Request>,std::shared_ptr<std_srvs::srv::Trigger::Response> r){stop_=true;r->success=true;r->message="Stop queued; bridge will stop, release and exit. Verify session shutdown result.";});
    timer_=create_wall_timer(50ms,[this]{publish();});
    worker_=std::thread([this]{work();});
  }
  ~Bridge() override {stop_=true;if(worker_.joinable())worker_.join();}
  bool done()const{return done_;}int result()const{return result_;}
  void request_stop(){stop_=true;if(inert_){result_=0;done_=true;}}
};
}
int main(int argc,char**argv) {
  rclcpp::init(argc,argv);int result=1;
  try {auto node=std::make_shared<wganavi::Bridge>();rclcpp::executors::SingleThreadedExecutor executor;executor.add_node(node);
    while(rclcpp::ok()&&!node->done())executor.spin_once(50ms);
    node->request_stop();while(!node->done())std::this_thread::sleep_for(20ms);result=node->result();
  }catch(const std::exception&e){std::cerr<<"dev_bridge: "<<e.what()<<'\n';}
  rclcpp::shutdown();return result;
}
