#pragma once
#include "experiment.hpp"

F fused_channel(const F &x, const F &h, float bias) {
  if (x.empty() || h.empty())
    return {};
  F y(x.size() + h.size() - 1);
  for (size_t i = 0; i < y.size(); i++) {
    float s = bias;
    for (size_t j = 0; j < h.size(); j++)
      if (i >= j && i - j < x.size())
        s += h[j] * x[i - j];
    y[i] = max(0.f, s);
  }
  return y;
}
