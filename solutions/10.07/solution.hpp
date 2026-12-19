#pragma once
#include "experiment.hpp"


D stencil(const D &x, int n) {
  valid(int(x.size()) == n * n);
  D y = x;
  for (int i = 0; i < n * n; i++) {
    y[i] = 4 * x[i];
    if (i >= n)
      y[i] -= x[i - n];
    if (i + n < n * n)
      y[i] -= x[i + n];
    if (i % n)
      y[i] -= x[i - 1];
    if (i % n != n - 1)
      y[i] -= x[i + 1];
  }
  return y;
}
