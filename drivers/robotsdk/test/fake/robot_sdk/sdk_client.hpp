#pragma once
#include <cstdlib>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <system_error>
#include <thread>
#include <chrono>
#include <vector>
namespace robot_sdk {
enum class CtrlSource { CTRL_SOURCE_UNKNOWN=0,CTRL_SOURCE_APP=1,CTRL_SOURCE_SDK=2,CTRL_SOURCE_OTHER=3 };
enum class EmergencyStatus { EMERGENCY_STATUS_UNKNOWN=0,EMERGENCY_STATUS_RECOVER=1,EMERGENCY_STATUS_STOP=2 };
enum class SportMode { SPORT_MODE_UNKNOWN=0,SPORT_MODE_GENERAL=1,SPORT_MODE_IN_PLACE=2,SPORT_MODE_STAIR=3 };
struct RobotState { CtrlSource control_source; EmergencyStatus hardware_emergency_status,software_emergency_status; SportMode sport_mode; };
struct ControlLostInfo {};
struct TakeControlAck { unsigned int error_code; };
struct ReleaseControlAck { unsigned int error_code; };
struct FaultData {};
using FaultDatas=std::vector<FaultData>;
class IDataCallback { public: virtual ~IDataCallback()=default;virtual void OnRobotStateData(const RobotState&) {} virtual void OnControlLost(const ControlLostInfo&) {} virtual void OnFaultData(const FaultDatas&) {} };
class IControlCallback { public: virtual ~IControlCallback()=default;virtual void OnTakeControlAck(const TakeControlAck&) {} virtual void OnReleaseControlAck(const ReleaseControlAck&) {} };
struct ConnectionConfig { bool auto_reconnect=false; int connect_timeout_ms=5000; };
inline void record(const std::string& s) { if (const char* p=std::getenv("WGANAVI_FAKE_LOG")) { std::ofstream f(p,std::ios::app); f<<s<<'\n'; } }
class SDKClient {
 std::shared_ptr<IDataCallback> cb_; std::shared_ptr<IControlCallback> control_; bool connected_=false;
public:
 SDKClient(std::function<void(const std::error_code&)>,ConnectionConfig) {}
 void SetDataCallback(std::shared_ptr<IDataCallback> c) { cb_=c; }
 void SetControlCallback(std::shared_ptr<IControlCallback> c) { control_=c; }
 std::error_code Connect(std::string,std::string,bool) {connected_=true;record("connect"); if (std::getenv("FAKE_SLOW_CONNECT")) std::this_thread::sleep_for(std::chrono::milliseconds(500)); cb_->OnRobotStateData({std::getenv("FAKE_APP_OWNER") ? CtrlSource::CTRL_SOURCE_APP : CtrlSource::CTRL_SOURCE_SDK,EmergencyStatus::EMERGENCY_STATUS_RECOVER,EmergencyStatus::EMERGENCY_STATUS_RECOVER,SportMode::SPORT_MODE_GENERAL});return {};}
 bool IsConnected() const { return connected_; }
 std::error_code TakeControl(int) {record("take");if (!std::getenv("FAKE_NO_TAKE_ACK")) control_->OnTakeControlAck({std::getenv("FAKE_REJECT_TAKE") ? 1u : 0u});return {};}
 std::error_code Move(float x,float y,float z,int) {record("move "+std::to_string(x)+" "+std::to_string(y)+" "+std::to_string(z)); if (x!=0 || y!=0 || z!=0) { if (std::getenv("FAKE_LOSS")) cb_->OnControlLost(ControlLostInfo{}); if (std::getenv("FAKE_FAULT")) cb_->OnFaultData(FaultDatas(1)); } return {};}
 std::error_code ReleaseControl(int) {record("release");if (!std::getenv("FAKE_NO_RELEASE_ACK")) control_->OnReleaseControlAck({0});return {};}
 std::error_code Disconnect(bool) {record("disconnect");connected_=false;return {};}
};
}
