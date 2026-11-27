#include "robot_sdk/sdk_client.hpp"
#include <atomic>
#include <chrono>
#include <iostream>
#include <memory>
#include <thread>
using namespace std::chrono_literals;
struct Observer : robot_sdk::IDataCallback {
 std::atomic<int> count{0},source{-1},available{0},lost{0};
 void OnRobotStateData(const robot_sdk::RobotState& s) override{source=(int)s.control_source;++count;}
 void OnControlAvailable(const robot_sdk::ControlAvailableInfo&) override{++available;}
 void OnControlLost(const robot_sdk::ControlLostInfo&) override{++lost;}
};
int main(){
 robot_sdk::ConnectionConfig cfg;cfg.auto_reconnect=false;cfg.connect_timeout_ms=4000;
 robot_sdk::SDKClient a([](const std::error_code& e){std::cerr<<"a_error="<<e.message()<<std::endl;},cfg),b([](const std::error_code& e){std::cerr<<"b_error="<<e.message()<<std::endl;},cfg);
 auto x=std::make_shared<Observer>();auto y=std::make_shared<Observer>();a.SetDataCallback(x);b.SetDataCallback(y);
 auto ea=a.Connect("192.168.168.168","8081",true);std::cout<<"connect_a="<<ea.message()<<std::endl;if(ea)return 1;std::this_thread::sleep_for(2s);
 auto eb=b.Connect("192.168.168.168","8081",true);std::cout<<"connect_b="<<eb.message()<<std::endl;if(eb){a.Disconnect(true);return 2;}std::this_thread::sleep_for(3s);
 std::cout<<"before_disconnect a_source="<<x->source<<" a_count="<<x->count<<" b_source="<<y->source<<" b_count="<<y->count<<" b_available="<<y->available<<" b_lost="<<y->lost<<std::endl;
 auto da=a.Disconnect(true);std::cout<<"disconnect_a="<<da.message()<<std::endl;std::this_thread::sleep_for(5s);
 std::cout<<"after_disconnect b_source="<<y->source<<" b_count="<<y->count<<" b_available="<<y->available<<" b_lost="<<y->lost<<std::endl;
 auto db=b.Disconnect(true);std::cout<<"disconnect_b="<<db.message()<<std::endl;return da||db?3:0;
}
