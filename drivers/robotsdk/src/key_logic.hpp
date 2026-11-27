#pragma once
#include <chrono>

// Keyboard input carries no key-up events over SSH. Commands expire unless
// repeat characters arrive; no command is latched across loss of input.
struct KeyCommand {
  float left = 0, forward = 0, yaw = 0;
};
class KeyLease {
  using Clock = std::chrono::steady_clock;
  KeyCommand cmd_{};
  Clock::time_point expires_{};
public:
  void input(char key, Clock::time_point now) {
    KeyCommand next{};
    switch (key) {
      case 'w': next.forward = 0.10f; break;
      case 's': next.forward = -0.10f; break;
      case 'a': next.left = 0.10f; break;
      case 'd': next.left = -0.10f; break;
      case 'q': next.yaw = 0.10f; break;
      case 'e': next.yaw = -0.10f; break;
      default: break;  // space, x and unknown keys immediately stop
    }
    cmd_ = next;
    expires_ = now + std::chrono::milliseconds(250);
  }
  KeyCommand at(Clock::time_point now) const {
    return now < expires_ ? cmd_ : KeyCommand{};
  }
};
