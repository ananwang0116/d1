#pragma once
#include <cmath>
#include <stdexcept>
#include <system_error>
#include "robot_sdk/sdk_client.hpp"

// Low-level SDK adapter only. This is not a ROS velocity controller or an arbiter.
// Values are normalized SDK units, NOT m/s. No control ownership is requested.
class V5RobotSDK {
  robot_sdk::SDKClient client_;
public:
  std::error_code connect(const std::string& host, const std::string& port) {
    return client_.Connect(host, port, true);
  }
  // The SDK cannot take control from the app. Callers must verify ownership
  // and exclude all other command sources before permitting motion.
  std::error_code take_control() { return client_.TakeControl(5000); }
  std::error_code release_control() { return client_.ReleaseControl(5000); }
  std::error_code move(float left, float forward, float yaw) {
    for (float v : {left, forward, yaw})
      if (!std::isfinite(v) || v < -1.f || v > 1.f)
        throw std::invalid_argument("SDK command must be finite and in [-1,1]");
    return client_.Move(left, forward, yaw, 500);
  }
  std::error_code stop() { return client_.Move(0.f, 0.f, 0.f, 500); }
  std::error_code disconnect() { return client_.Disconnect(true); }
};
