#pragma once
#include "experiment.hpp"

float horizontal(const F &x) {
  auto a = vdupq_n_f32(0), b = a;
  size_t i = 0;
  for (; i + 8 <= x.size(); i += 8) {
    a = vaddq_f32(a, vld1q_f32(x.data() + i));
    b = vaddq_f32(b, vld1q_f32(x.data() + i + 4));
  }
  return accumulate(x.begin() + i, x.end(), vaddvq_f32(vaddq_f32(a, b)));
}
