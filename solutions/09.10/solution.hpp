#pragma once
#include "experiment.hpp"

F asm_mm(const F &a, const F &b, int m, int k, int n) {
  F c(m * n);
  for (int i = 0; i < m; i++) {
    int j = 0;
    for (; j + 4 <= n; j += 4) {
      float32x4_t sum = vdupq_n_f32(0);
      for (int p = 0; p < k; p++) {
        auto u = vld1q_f32(&b[p * n + j]);
        auto v = vdupq_n_f32(a[i * k + p]);
        asm volatile("fmla %0.4s,%1.4s,%2.4s" : "+w"(sum) : "w"(u), "w"(v));
      }
      vst1q_f32(c.data() + i * n + j, sum);
    }
    for (; j < n; j++)
      for (int p = 0; p < k; p++)
        c[i * n + j] += a[i * k + p] * b[p * n + j];
  }
  return c;
}
