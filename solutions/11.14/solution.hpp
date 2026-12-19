#pragma once
#include "experiment.hpp"

#include "../11.09/solution.hpp"
W infer_usage(int loops) {
  rusage a{}, b{};
  F x = signal(4096), h = signal(9);
  getrusage(RUSAGE_SELF, &a);
  for (int i = 0; i < loops; i++) {
    auto y = fused_channel(x, h, 1);
    escape_value(y);
  }
  getrusage(RUSAGE_SELF, &b);
  return {U(b.ru_minflt - a.ru_minflt), U(b.ru_nvcsw - a.ru_nvcsw), U(b.ru_maxrss)};
}
