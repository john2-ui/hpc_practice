#pragma once
#include "experiment.hpp"

D axpy_system(D y, const D &x, double a) {
  valid(x.size() == y.size());
  if (!x.empty())
    cblas_daxpy(int(x.size()), a, x.data(), 1, y.data(), 1);
  return y;
}
