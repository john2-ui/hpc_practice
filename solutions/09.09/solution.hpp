#pragma once
#include "experiment.hpp"

F neon_mm(const F &a, const F &b, int m, int k, int n) {
  F c(m * n);
  for (int i = 0; i < m; i++) {
    int j = 0;
    for (; j + 4 <= n; j += 4) {
      float32x4_t sum = vdupq_n_f32(0);
      for (int p = 0; p < k; p++)
        sum = vfmaq_n_f32(sum, vld1q_f32(&b[p * n + j]), a[i * k + p]);
      vst1q_f32(c.data() + i * n + j, sum);
    }
    for (; j < n; j++)
      for (int p = 0; p < k; p++)
        c[i * n + j] += a[i * k + p] * b[p * n + j];
  }
  return c;
}
