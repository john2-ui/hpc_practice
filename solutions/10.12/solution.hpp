#pragma once
#include "experiment.hpp"

pair<D, V> omp_mv(const CSR &a, const D &x) {
  D y(a.rows);
  V cpu(a.rows);
#pragma omp parallel for schedule(static)
  for (int i = 0; i < a.rows; i++) {
    cpu[i] = sched_getcpu();
    for (int k = a.ptr[i]; k < a.ptr[i + 1]; k++)
      y[i] += a.val[k] * x[a.col[k]];
  }
  return {y, cpu};
}
