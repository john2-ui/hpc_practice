#pragma once
#include "experiment.hpp"

F tile_mm(const F &a, const F &b, int m, int k, int n, int bm, int bk, int bn) {
  valid(min({bm, bk, bn}) > 0);
  F c(m * n);
  for (int r = 0; r < m; r += bm)
    for (int t = 0; t < k; t += bk)
      for (int s = 0; s < n; s += bn)
        for (int i = r; i < min(m, r + bm); i++)
          for (int p = t; p < min(k, t + bk); p++)
            for (int j = s; j < min(n, s + bn); j++)
              c[i * n + j] += a[i * k + p] * b[p * n + j];
  return c;
}
