#pragma once
#include "experiment.hpp"

float dot4(const F &a, const F &b, bool fused) {
  float32x4_t z = vdupq_n_f32(0);
  size_t i = 0;
  for (; i + 4 <= a.size(); i += 4) {
    auto x = vld1q_f32(a.data() + i), y = vld1q_f32(b.data() + i);
    if (fused)
      z = vfmaq_f32(z, x, y);
    else {
      auto p = vmulq_f32(x, y);
      asm volatile("" : "+w"(p));
      z = vaddq_f32(z, p);
    }
  }
  float r = vaddvq_f32(z);
  for (; i < a.size(); i++) {
    if (fused)
      r = fma(a[i], b[i], r);
    else {
      volatile float p = a[i] * b[i];
      r += p;
    }
  }
  return r;
}
