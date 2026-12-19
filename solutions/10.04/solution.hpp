#pragma once
#include "experiment.hpp"

D spmv(const CSR &a, const D &x) {
  valid(int(x.size()) == a.cols);
  D y(a.rows);
  for (int i = 0; i < a.rows; i++) {
    double s = 0;
    for (int j = a.ptr[i]; j < a.ptr[i + 1]; j++)
      s += a.val[j] * x[a.col[j]];
    y[i] = s;
  }
  return y;
}
