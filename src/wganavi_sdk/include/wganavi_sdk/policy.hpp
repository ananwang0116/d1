#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace wganavi {
struct Command { double forward=0,left=0,yaw=0; };
inline Command normalized(Command c) {
  if (!std::isfinite(c.forward)||!std::isfinite(c.left)||!std::isfinite(c.yaw))
    throw std::invalid_argument("nonfinite velocity");
  // Verified public SDK LOW mapping: longitudinal 1m/s, lateral .5m/s,
  // yaw 1.5rad/s. Only used after ACK and RobotState confirm LOW.
  return {std::clamp(c.forward,-.50,.50),std::clamp(c.left,-.50,.50)/.5,
          std::clamp(c.yaw,-.50,.50)/1.5};
}
inline Command leased(Command c,double age) {return age>=0 && age<.25 ? c : Command{};}
}
