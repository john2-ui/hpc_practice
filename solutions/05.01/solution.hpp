#pragma once
#include "experiment.hpp"

U pipeline(const W &a) {
  U s = 0;
  for (auto v : a) {
    auto unused = v * 7;
    (void)unused;
    s += v * 8 + (v - v);
  }
  return s;
}
