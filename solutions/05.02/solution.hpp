#pragma once
#include "experiment.hpp"

void scaled_copy(float *dst, const float *src, int n, bool overlap) {
  if (overlap) {
    F t(src, src + n);
    for (int i = 0; i < n; i++)
      dst[i] = 2 * t[i];
  } else {
    auto fast = [](float *__restrict d, const float *__restrict s, int k) {
      for (int i = 0; i < k; i++)
        d[i] = 2 * s[i];
    };
    fast(dst, src, n);
  }
}
