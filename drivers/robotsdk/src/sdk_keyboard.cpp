// SDK keyboard worker for wganavi. Not a complete control session: it may only
// be run by the future supervisor after confirmed exclusive control preflight.
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <poll.h>
#include <string>
#include <sys/prctl.h>
#include <termios.h>
#include <thread>
#include <unistd.h>
#include "key_logic.hpp"
#include "robot_sdk/sdk_client.hpp"

namespace {
using Clock = std::chrono::steady_clock;
volatile std::sig_atomic_t stopping = 0;
void signal_handler(int) { stopping = 1; }
long long now_ms() { return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now().time_since_epoch()).count(); }
class State : public robot_sdk::IDataCallback, public robot_sdk::IControlCallback {
public:
  std::atomic<int> source{0}, hw{0}, sw{0}, mode{0};
  std::atomic<long long> last_ms{0};
  std::atomic<bool> lost{false}, fault{false};
  // -1 means no acknowledgement; a successful write is not an ACK.
  std::atomic<int> take_ack{-1}, release_ack{-1};
  void OnRobotStateData(const robot_sdk::RobotState& data) override {
    source.store(static_cast<int>(data.control_source));
    hw.store(static_cast<int>(data.hardware_emergency_status));
    sw.store(static_cast<int>(data.software_emergency_status));
    mode.store(static_cast<int>(data.sport_mode));
    last_ms.store(now_ms());
  }
  void OnControlLost(const robot_sdk::ControlLostInfo&) override { lost.store(true); }
  void OnTakeControlAck(const robot_sdk::TakeControlAck& ack) override { take_ack.store(ack.error_code == 0 ? 0 : 1); }
  void OnReleaseControlAck(const robot_sdk::ReleaseControlAck& ack) override { release_ack.store(ack.error_code == 0 ? 0 : 1); }
  void OnFaultData(const robot_sdk::FaultDatas& faults) override {
    // Latch all reported faults; require a fresh session after investigation.
    if (!faults.empty()) fault.store(true);
  }
  bool fresh() const { auto t=last_ms.load(); return t>0 && now_ms()-t<2500; }
  bool can_drive() const {
    return fresh() && !lost.load() && !fault.load() &&
      source.load()==static_cast<int>(robot_sdk::CtrlSource::CTRL_SOURCE_SDK) &&
      hw.load()==static_cast<int>(robot_sdk::EmergencyStatus::EMERGENCY_STATUS_RECOVER) &&
      sw.load()==static_cast<int>(robot_sdk::EmergencyStatus::EMERGENCY_STATUS_RECOVER) &&
      mode.load()==static_cast<int>(robot_sdk::SportMode::SPORT_MODE_GENERAL);
  }
};
class RawTerminal {
  termios saved_{}; bool changed_=false;
public:
  bool start() {
    if (!isatty(STDIN_FILENO) || tcgetattr(STDIN_FILENO,&saved_)!=0) return false;
    termios raw=saved_; raw.c_lflag &= static_cast<tcflag_t>(~(ICANON|ECHO));
    raw.c_cc[VMIN]=0;raw.c_cc[VTIME]=0;
    changed_=tcsetattr(STDIN_FILENO,TCSANOW,&raw)==0;
    return changed_;
  }
  ~RawTerminal() { if (changed_) tcsetattr(STDIN_FILENO,TCSANOW,&saved_); }
};
}

int main(int argc,char** argv) {
  if (argc != 2 || std::strcmp(argv[1],"--supervised") != 0 ||
      !std::getenv("WGANAVI_EXCLUSIVE_CHECKED") || std::strcmp(std::getenv("WGANAVI_EXCLUSIVE_CHECKED"),"1") != 0) {
    std::cerr << "This worker requires an implemented exclusive-control supervisor; direct start is disabled.\n";
    return 2;
  }
  std::signal(SIGINT,signal_handler);std::signal(SIGTERM,signal_handler);std::signal(SIGHUP,signal_handler);
  const pid_t parent=getppid();
  if (parent <= 1 || prctl(PR_SET_PDEATHSIG,SIGTERM) != 0 || getppid()!=parent) {
    std::cerr << "Supervisor is unavailable.\n"; return 2;
  }
  RawTerminal terminal;
  if (!terminal.start()) { std::cerr << "An interactive terminal is required.\n"; return 2; }
  auto state=std::make_shared<State>();
  robot_sdk::ConnectionConfig config; config.auto_reconnect=false; config.connect_timeout_ms=5000;
  robot_sdk::SDKClient client([](const std::error_code&) { stopping=1; }, config);
  client.SetDataCallback(state);
  client.SetControlCallback(state);
  bool connected=false, take_attempted=false, acquired=false;
  int result=1;
  do {
    auto ec=client.Connect("192.168.168.168","8081",true);
    if (ec) { std::cerr << "SDK connect failed: " << ec.message() << '\n'; break; }
    connected=true;
    auto deadline=Clock::now()+std::chrono::seconds(4);
    while (!stopping && !state->fresh() && Clock::now()<deadline) std::this_thread::sleep_for(std::chrono::milliseconds(20));
    if (!state->fresh() || state->source.load()==static_cast<int>(robot_sdk::CtrlSource::CTRL_SOURCE_APP)) {
      std::cerr << "SDK state unavailable or APP holds control.\n"; break;
    }
    if (stopping) { std::cerr << "Control request cancelled.\n"; break; }
    take_attempted=true;
    // IControlCallback is documented for non-blocking requests.
    ec=client.TakeControl(0);
    if (ec) { std::cerr << "TakeControl failed: " << ec.message() << '\n'; break; }
    deadline=Clock::now()+std::chrono::seconds(4);
    while (!stopping && state->take_ack.load()==-1 && Clock::now()<deadline && client.IsConnected())
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    if (state->take_ack.load()!=0) { std::cerr << "TakeControl acknowledgement missing or rejected.\n"; break; }
    acquired=true;
    deadline=Clock::now()+std::chrono::seconds(4);
    while (!stopping && !state->can_drive() && Clock::now()<deadline && !state->lost.load())
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    if (!state->can_drive()) { std::cerr << "No verified SDK control, released e-stop, or general mode.\n"; break; }
    std::cout << "w/s: 前后, a/d: 左右, q/e: 转向, space/x: 停止, Ctrl+C: 退出。键盘无自动避障。\n" << std::flush;
    KeyLease lease;
    while (!stopping && client.IsConnected() && state->can_drive()) {
      pollfd fd{STDIN_FILENO,POLLIN,0}; int ret=poll(&fd,1,50);
      if (ret<0) { if (stopping) break; std::cerr<<"terminal poll failed\n"; break; }
      if (fd.revents & (POLLHUP|POLLERR|POLLNVAL)) { std::cerr<<"terminal disconnected\n"; break; }
      if (ret>0 && (fd.revents&POLLIN)) {
        char buf[64]; ssize_t n=read(STDIN_FILENO,buf,sizeof(buf));
        if (n<=0) break;
        for (ssize_t i=0;i<n;i++) { if (buf[i]==27) stopping=1; else lease.input(buf[i],Clock::now()); }
      }
      if (stopping || !state->can_drive()) break;
      auto c=lease.at(Clock::now());
      ec=client.Move(c.left,c.forward,c.yaw,200);
      if (ec) { std::cerr<<"SDK command failed: "<<ec.message()<<'\n'; break; }
    }
    result = stopping ? 0 : 1;
  } while(false);
  // On control loss do not send a stop to a different owner. A synchronous SDK
  // timeout is not proof of a physical stop; the supervisor must report failures.
  if (acquired && (state->lost.load() || !client.IsConnected() ||
      state->source.load()!=static_cast<int>(robot_sdk::CtrlSource::CTRL_SOURCE_SDK))) {
    std::cerr << "Control or connection lost; stop and release cannot be confirmed.\n";
    result=1;
  }
  if (connected && acquired && !state->lost.load() && client.IsConnected() &&
      state->source.load()==static_cast<int>(robot_sdk::CtrlSource::CTRL_SOURCE_SDK)) {
    auto ec=client.Move(0,0,0,500);
    if (ec) { std::cerr<<"Stop failed: "<<ec.message()<<'\n'; result=1; }
  }
  if (connected && acquired && !state->lost.load() && client.IsConnected() &&
      state->source.load()==static_cast<int>(robot_sdk::CtrlSource::CTRL_SOURCE_SDK)) {
    auto ec=client.ReleaseControl(0);
    if (ec) { std::cerr<<"ReleaseControl failed: "<<ec.message()<<'\n'; result=1; }
    else {
      auto deadline=Clock::now()+std::chrono::seconds(4);
      while (state->release_ack.load()==-1 && Clock::now()<deadline && client.IsConnected())
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
      if (state->release_ack.load()!=0) { std::cerr<<"ReleaseControl acknowledgement missing or rejected.\n"; result=1; }
    }
  }
  if (connected && take_attempted && !acquired) {
    std::cerr << "Control request did not complete; ownership must be checked externally.\n";
  }
  if (connected) {
    auto ec=client.Disconnect(true);
    if (ec) { std::cerr<<"Disconnect failed: "<<ec.message()<<'\n'; result=1; }
  }
  return result;
}
