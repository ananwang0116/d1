#include "robot_sdk/sdk_client.hpp"
#include <atomic>
#include <chrono>
#include <iostream>
#include <memory>
#include <thread>
using namespace std::chrono_literals;
struct State : robot_sdk::IDataCallback, robot_sdk::IControlCallback {
  std::atomic<int> take{-1}, release{-1}, source{-1}, hw{-1}, sw{-1}, mode{-1}, head{-1}, lost{0}, count{0};
  void OnRobotStateData(const robot_sdk::RobotState& s) override {source=(int)s.control_source;hw=(int)s.hardware_emergency_status;sw=(int)s.software_emergency_status;mode=(int)s.sport_mode;head=(int)s.head_direction;++count;}
  void OnControlLost(const robot_sdk::ControlLostInfo&) override {lost=1;}
  void OnTakeControlAck(const robot_sdk::TakeControlAck& a) override {take=a.error_code;std::cerr<<"take_ack="<<a.error_code<<" reason="<<a.reason<<std::endl;}
  void OnReleaseControlAck(const robot_sdk::ReleaseControlAck& a) override {release=a.error_code;std::cerr<<"release_ack="<<a.error_code<<" reason="<<a.reason<<std::endl;}
};
int main(){
 robot_sdk::ConnectionConfig cfg; cfg.auto_reconnect=false;cfg.connect_timeout_ms=4000;
 robot_sdk::SDKClient c([](const std::error_code& e){std::cerr<<"sdk_error="<<e.message()<<std::endl;},cfg);
 auto s=std::make_shared<State>();c.SetDataCallback(s);c.SetControlCallback(s);
 auto ec=c.Connect("192.168.168.168","8081",true);std::cout<<"connect="<<ec.message()<<std::endl;if(ec)return 1;
 for(int i=0;i<50&&s->count==0;i++)std::this_thread::sleep_for(100ms);
 std::cout<<"initial source="<<s->source<<" hw="<<s->hw<<" sw="<<s->sw<<" mode="<<s->mode<<" head="<<s->head<<std::endl;
 if(!s->count||s->source==1||s->hw!=1||s->sw!=1||s->mode!=1||s->head!=1){std::cerr<<"initial state unsuitable; no takeover"<<std::endl;c.Disconnect(true);return 2;}
 ec=c.TakeControl(0);std::cout<<"take_write="<<ec.message()<<std::endl;
 for(int i=0;i<50&&s->take==-1&&c.IsConnected();i++)std::this_thread::sleep_for(100ms);
 bool ok=!ec&&s->take==0&&s->source==2&&s->hw==1&&s->sw==1&&s->mode==1&&s->head==1&&!s->lost;
 if(ok){for(int i=0;i<10&&c.IsConnected()&&!s->lost&&s->source==2&&s->hw==1&&s->sw==1;i++){ec=c.Move(0,0,0,300);if(ec){ok=false;break;}std::this_thread::sleep_for(100ms);}std::cout<<"zero_only_complete="<<ok<<std::endl;}
 else std::cerr<<"no zero command: takeover not confirmed"<<std::endl;
 auto release_ec=c.ReleaseControl(0);std::cout<<"release_write="<<release_ec.message()<<std::endl;
 for(int i=0;i<50&&s->release==-1&&c.IsConnected();i++)std::this_thread::sleep_for(100ms);
 std::cout<<"final source="<<s->source<<" take_ack="<<s->take<<" release_ack="<<s->release<<" lost="<<s->lost<<std::endl;
 c.Disconnect(true);return ok&&s->release==0?0:3;
}
