#pragma once
#include "experiment.hpp"

F register_mm(const F &a, const F &b, int m, int k, int n) {
  F c(m * n);
  for (int i = 0; i < m; i += 2)
    for (int j = 0; j < n; j += 4) {
      float r[2][4]{};
      for (int t = 0; t < k; t++)
        for (int u = 0; u < 2 && i + u < m; u++)
          for (int v = 0; v < 4 && j + v < n; v++)
            r[u][v] += a[(i + u) * k + t] * b[t * n + j + v];
      for (int u = 0; u < 2 && i + u < m; u++)
        for (int v = 0; v < 4 && j + v < n; v++)
          c[(i + u) * n + j + v] = r[u][v];
    }
  return c;
}
