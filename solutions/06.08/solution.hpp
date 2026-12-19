#pragma once
#include "experiment.hpp"

F poly(const F &x, bool tree) {
  F y(x.size());
  size_t i = 0;
  for (; i + 4 <= x.size(); i += 4) {
    auto v = vld1q_f32(x.data() + i);
    auto c = [](float s) { return vdupq_n_f32(s); };
    auto z =
        tree ? vfmaq_f32(vfmaq_f32(c(1), c(2), v), vmulq_f32(v, v), vfmaq_f32(c(3), c(4), v))
             : vfmaq_f32(c(1), v, vfmaq_f32(c(2), v, vfmaq_f32(c(3), c(4), v)));
    vst1q_f32(y.data() + i, z);
  }
  for (; i < x.size(); i++)
    y[i] = 1 + x[i] * (2 + x[i] * (3 + 4 * x[i]));
  return y;
}
