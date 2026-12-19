#pragma once
#include "experiment.hpp"

F vec_add(const F &x, const F &b) {
  F y(x.size());
  size_t i = 0;
  for (; i + 4 <= x.size(); i += 4) {
    auto v = vld1q_f32(x.data() + i);
    auto z = vaddq_f32(v, vld1q_f32(b.data() + i));
    vst1q_f32(y.data() + i, z);
  }
  for (; i < x.size(); i++)
    y[i] = x[i] + b[i];
  return y;
}
