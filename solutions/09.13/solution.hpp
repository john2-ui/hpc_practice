#pragma once
#include "experiment.hpp"

F accelerate_mm(const F &a, const F &b, int m, int k, int n) {
  F c(m * n);
  if (m && n && k)
    cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, m, n, k, 1, a.data(), k, b.data(), n,
                0, c.data(), n);
  return c;
}
