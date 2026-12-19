#pragma once
#include "experiment.hpp"

F lowered(const Mat &x, const Mat &h, int pad) {
  int n = x[0].size(), k = h[0].size(), m = max(0, n + 2 * pad - k + 1);
  F b;
  for (auto &v : h)
    b.insert(b.end(), v.rbegin(), v.rend());
  Mat a(m, F(b.size()));
  for (int i = 0; i < m; i++)
    for (int c = 0; c < int(x.size()); c++)
      for (int j = 0; j < k; j++)
        if (i + j >= pad && i + j - pad < n)
          a[i][c * k + j] = x[c][i + j - pad];
  F r;
  for (auto &v : a)
    r.push_back(inner_product(v.begin(), v.end(), b.begin(), 0.f));
  return r;
}
