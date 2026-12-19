#pragma once
#include "experiment.hpp"

F threaded_mm(const F &a, const F &b, int m, int k, int n, int threads) {
  F c(m * n);
  F panel = b;
  workers(threads, [&](int t) {
    for (int i = m * t / threads; i < m * (t + 1) / threads; i++)
      for (int p = 0; p < k; p++)
        for (int j = 0; j < n; j++)
          c[i * n + j] += a[i * k + p] * panel[p * n + j];
  });
  return c;
}
