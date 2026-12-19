#pragma once
#include "experiment.hpp"

CSR poisson(int n) {
  valid(n > 0);
  CSR a{n * n, n * n, {0}, {}, {}};
  for (int i = 0; i < n * n; i++) {
    auto add = [&](int j, double v) {
      a.col.push_back(j);
      a.val.push_back(v);
    };
    if (i >= n)
      add(i - n, -1);
    if (i % n)
      add(i - 1, -1);
    add(i, 4);
    if (i % n != n - 1)
      add(i + 1, -1);
    if (i + n < n * n)
      add(i + n, -1);
    a.ptr.push_back(a.col.size());
  }
  return a;
}
