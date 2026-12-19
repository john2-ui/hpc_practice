#pragma once
#include "experiment.hpp"

long long fused_scan(const V &x, int t, bool fused) {
  long long s = 0;
  if (fused) {
    for (int i : x)
      if (i >= t)
        s += 2LL * i + 1;
  } else {
    vector<long long> a;
    for (int i : x)
      if (i >= t)
        a.push_back(2LL * i + 1);
    s = accumulate(a.begin(), a.end(), 0LL);
  }
  return s;
}
