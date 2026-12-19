#pragma once
#include "experiment.hpp"

F ordering(const F &a, const F &b, int m, int k, int n, int order) {
  F c(m * n);
  auto add = [&](int i, int j, int p) { c[i * n + j] += a[i * k + p] * b[p * n + j]; };
  if (!order) {
    for (int i = 0; i < m; i++)
      for (int j = 0; j < n; j++)
        for (int p = 0; p < k; p++)
          add(i, j, p);
  } else if (order == 1) {
    for (int i = 0; i < m; i++)
      for (int p = 0; p < k; p++)
        for (int j = 0; j < n; j++)
          add(i, j, p);
  } else
    for (int p = 0; p < k; p++)
      for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
          add(i, j, p);
  return c;
}
