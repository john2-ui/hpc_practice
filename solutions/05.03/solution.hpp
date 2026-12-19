#pragma once
#include "experiment.hpp"
U link_step(U x);

U link_sum(const W &a) {
  U s = 0;
  for (auto x : a)
    s += link_step(x);
  return s;
}
