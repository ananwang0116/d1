#include "v5_sdk.hpp"
// Compiled and linked only, never executed. Forces the linker to resolve SDK methods.
int sdk_link_probe(const std::string& host, const std::string& port) {
  V5RobotSDK sdk;
  if (sdk.connect(host, port)) return 1;
  if (sdk.take_control()) return 5;
  if (sdk.move(0, 0, 0)) return 2;
  if (sdk.stop()) return 3;
  if (sdk.release_control()) return 6;
  return sdk.disconnect() ? 4 : 0;
}
int main() { return 0; }
