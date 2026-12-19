#pragma once
#include "experiment.hpp"

F gemv(const F &a, int m, int n, int ld, const F &x, bool trans) {
  valid(ld >= n);
  F y(trans ? n : m);
  for (int i = 0; i < m; i++)
    for (int j = 0; j < n; j++)
      y[trans ? j : i] += a[i * ld + j] * x[trans ? i : j];
  return y;
}
