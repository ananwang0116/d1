#include "key_logic.hpp"
#include <cassert>
int main() {
  using namespace std::chrono;
  KeyLease keys;
  const auto t=steady_clock::now();
  assert(keys.at(t).forward==0);
  keys.input('w',t);
  assert(keys.at(t+milliseconds(249)).forward>0);
  assert(keys.at(t+milliseconds(250)).forward==0);
  keys.input('a',t+milliseconds(300));
  assert(keys.at(t+milliseconds(301)).left>0);
  keys.input(' ',t+milliseconds(302));
  assert(keys.at(t+milliseconds(303)).left==0);
}
