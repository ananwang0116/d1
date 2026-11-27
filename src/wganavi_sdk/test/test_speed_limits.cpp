#include <cassert>
#include <cmath>
#include "wganavi_sdk/policy.hpp"
int main() {
  const auto full = wganavi::normalized({.5, .5, .5});
  assert(std::abs(full.forward-.5)<1e-12);
  assert(std::abs(full.left-1.)<1e-12);
  assert(std::abs(full.yaw-1./3.)<1e-12);
  const auto clipped = wganavi::normalized({2., -2., 2.});
  assert(clipped.forward == .5 && clipped.left == -1.);
  assert(std::abs(clipped.yaw-1./3.)<1e-12);
  const auto expired = wganavi::leased(full, .251);
  assert(expired.forward == 0 && expired.left == 0 && expired.yaw == 0);
}
