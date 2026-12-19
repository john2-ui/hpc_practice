#pragma once
#include "experiment.hpp"

CSR assemble(int m, int n, const vector<Entry> &e) {
  valid(m >= 0 && n >= 0);
  map<pair<int, int>, double> v;
  for (auto t : e) {
    valid(t.r >= 0 && t.r < m && t.c >= 0 && t.c < n);
    v[{t.r, t.c}] += t.v;
  }
  CSR a{m, n, V(m + 1), {}, {}};
  for (auto [ij, z] : v)
    if (z != 0) {
      a.ptr[ij.first + 1]++;
      a.col.push_back(ij.second);
      a.val.push_back(z);
    }
  partial_sum(a.ptr.begin(), a.ptr.end(), a.ptr.begin());
  return a;
}
