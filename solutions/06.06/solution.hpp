#pragma once
#include "experiment.hpp"

F positive_mask(const F &x) {
  F y(x.size());
  size_t i = 0;
  for (; i + 4 <= x.size(); i += 4) {
    auto v = vld1q_f32(x.data() + i);
    auto z = vbslq_f32(vcgtq_f32(v, vdupq_n_f32(0)), v, vdupq_n_f32(0));
    vst1q_f32(y.data() + i, z);
  }
  for (; i < x.size(); i++)
    y[i] = x[i] > 0 ? x[i] : 0.f;
  return y;
}
