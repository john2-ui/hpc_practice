#pragma once
#include "experiment.hpp"

F transpose_tile(const F &a, int m, int n, int b) {
  valid(b > 0);
  F y(m * n);
  for (int i = 0; i < m; i += b)
    for (int j = 0; j < n; j += b)
      for (int r = i; r < min(i + b, m); r++)
        for (int c = j; c < min(j + b, n); c++)
          y[c * m + r] = a[r * n + c];
  return y;
}
