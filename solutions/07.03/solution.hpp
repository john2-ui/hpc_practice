#pragma once
#include "experiment.hpp"

double parallel_sum(const D &x, int p) {
  D s(p);
  workers(p, [&](int t) {
    s[t] = accumulate(x.begin() + x.size() * t / p, x.begin() + x.size() * (t + 1) / p, 0.);
  });
  for (int d = 1; d < p; d *= 2)
    for (int i = 0; i + d < p; i += 2 * d)
      s[i] += s[i + d];
  return s[0];
}
