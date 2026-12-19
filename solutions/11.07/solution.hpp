#pragma once
#include "experiment.hpp"

F channels(const Mat &x, const Mat &h, int pad) {
  if (x.empty() || h.empty())
    return {};
  int n = x[0].size(), k = h[0].size();
  F y(max(0, n + 2 * pad - k + 1));
  for (int i = 0; i < int(y.size()); i++)
    for (int c = 0; c < int(x.size()); c++)
      for (int j = 0; j < k; j++) {
        int u = i + j - pad;
        if (u >= 0 && u < n)
          y[i] += x[c][u] * h[c][k - 1 - j];
      }
  return y;
}
