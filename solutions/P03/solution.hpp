#pragma once
#include "experiment.hpp"
struct Measure {
  int bytes;
  double latency, bandwidth;
};
vector<Measure> profile_memory(int cap);
#include "../03.01/solution.hpp"
vector<Measure> profile_memory(int cap) {
  valid(cap >= 65536 && cap <= 1 << 28);
  vector<Measure> r;
  for (int b = 4096; b <= cap; b *= 2) {
    int n = b / 4;
    auto p = cycle_map(shuffled(n));
    auto x = signal(n);
    F y(n);
    auto t = sample("ring", [&] {
      int j = 0;
      for (int k = 0; k < n; k++)
        j = p[j];
      return j;
    });
    auto c = sample("copy", [&] {
      copy(x.begin(), x.end(), y.begin());
      return y.data();
    });
    CHECK(y == x);
    r.push_back({b, t / n, 2 * b / max(c, 1.)});
  }
  return r;
}
V knees(const D &y, double ratio) {
  valid(ratio > 1);
  V r;
  for (int i = 2; i + 1 < int(y.size()); i++)
    if (min(y[i], y[i + 1]) >= ratio * max(y[i - 1], y[i - 2]))
      r.push_back(i);
  return r;
}
