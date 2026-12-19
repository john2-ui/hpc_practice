#pragma once
#include "experiment.hpp"

F reciprocal(const F &x, int steps) {
  F y(x.size());
  size_t i = 0;
  for (; i + 4 <= x.size(); i += 4) {
    auto v = vld1q_f32(x.data() + i);
    auto z = vrecpeq_f32(v);
    for (int j = 0; j < steps; j++)
      z = vmulq_f32(z, vrecpsq_f32(v, z));
    vst1q_f32(y.data() + i, z);
  }
  for (; i < x.size(); i++)
    y[i] = 1.f / x[i];
  return y;
}
