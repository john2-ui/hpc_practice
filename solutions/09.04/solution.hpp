#pragma once
#include "experiment.hpp"

F contract_mm(const F &a, const F &b, int m, int k, int n, F c, int lda, int ldb, int ldc,
              float alpha, float beta) {
  valid(lda >= k && ldb >= n && ldc >= n);
  for (int i = 0; i < m; i++)
    for (int j = 0; j < n; j++) {
      float s = 0;
      if (alpha != 0)
        for (int p = 0; p < k; p++)
          s += a[i * lda + p] * b[p * ldb + j];
      c[i * ldc + j] = alpha * s + (beta == 0 ? 0 : beta * c[i * ldc + j]);
    }
  return c;
}
