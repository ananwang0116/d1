// Offline-only implementation of the *real installed SDK header*; never ships.
#include "robot_sdk/sdk_client.hpp"
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <thread>
namespace robot_sdk {
namespace {std::shared_ptr<IDataCallback> data;std::shared_ptr<IControlCallback> ctrl;std::atomic<bool> connected{false};std::thread updates;RobotState state{};std::mutex mutex;
void log(std::string s){if(auto p=std::getenv("FAKE_SDK_LOG")){std::ofstream f(p,std::ios::app);f<<s<<'\n';}}
void emit(){RobotState s;{std::lock_guard<std::mutex> l(mutex);s=state;}data->OnRobotStateData(s);}
}
SDKClient::SDKClient(ErrorHandler,ConnectionConfig,TransportProtocol){}
SDKClient::~SDKClient(){connected=false;if(updates.joinable())updates.join();}
void SDKClient::SetDataCallback(std::shared_ptr<IDataCallback> d){data=d;}
void SDKClient::SetControlCallback(std::shared_ptr<IControlCallback> c){ctrl=c;}
bool SDKClient::IsConnected()const{return connected;}
std::error_code SDKClient::Connect(std::string,std::string,bool,ConnectHandler){log("connect");connected=true;state.control_source=std::getenv("FAKE_APP")?CtrlSource::CTRL_SOURCE_APP:CtrlSource::CTRL_SOURCE_OTHER;state.hardware_emergency_status=state.software_emergency_status=EmergencyStatus::EMERGENCY_STATUS_RECOVER;state.sport_mode=std::getenv("FAKE_STAIR")?SportMode::SPORT_MODE_STAIR:SportMode::SPORT_MODE_GENERAL;state.head_direction=HeadDirection::HEAD_DIRECTION_HEAD;state.speed_level=SpeedLevel::SPEED_LEVEL_SLOW;emit();updates=std::thread([]{while(connected){std::this_thread::sleep_for(std::chrono::milliseconds(std::getenv("FAKE_ONE_HZ")?1000:50));if(!std::getenv("FAKE_STALE"))emit();}});return {};}
std::error_code SDKClient::TakeControl(int,WriteHandler){log("take");if(!std::getenv("FAKE_NO_ACK")){ctrl->OnTakeControlAck({0,""});{std::lock_guard<std::mutex> l(mutex);state.control_source=CtrlSource::CTRL_SOURCE_SDK;}emit();}return {};}
std::error_code SDKClient::SetMode(int m,int,WriteHandler){log("mode "+std::to_string(m));if(!std::getenv("FAKE_NO_MODE_ACK")){ctrl->OnMode(m);{std::lock_guard<std::mutex> l(mutex);state.sport_mode=static_cast<SportMode>(m);}emit();}return {};}
std::error_code SDKClient::SetSpeed(int s,int,WriteHandler){log("speed "+std::to_string(s));if(!std::getenv("FAKE_NO_SPEED_ACK")){ctrl->OnSpeed(s);{std::lock_guard<std::mutex> l(mutex);state.speed_level=static_cast<SpeedLevel>(s);}emit();}return {};}
std::error_code SDKClient::Move(float x,float y,float z,int,WriteHandler){log("move "+std::to_string(x)+" "+std::to_string(y)+" "+std::to_string(z));if(x||y||z){if(std::getenv("FAKE_FAULT"))data->OnFaultData(FaultDatas(1));if(std::getenv("FAKE_LOST")){{std::lock_guard<std::mutex> l(mutex);state.control_source=CtrlSource::CTRL_SOURCE_APP;}data->OnControlLost({});emit();}}return {};}
std::error_code SDKClient::ReleaseControl(int,WriteHandler){log("release");ctrl->OnReleaseControlAck({0,""});if(!std::getenv("FAKE_STICKY_OWNER")){{std::lock_guard<std::mutex> l(mutex);state.control_source=CtrlSource::CTRL_SOURCE_OTHER;}emit();}return {};}
std::error_code SDKClient::Disconnect(bool,DisConnectHandler){log("disconnect");connected=false;if(updates.joinable())updates.join();return {};}
}
