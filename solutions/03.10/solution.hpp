#pragma once
#include "experiment.hpp"

map<string, U> topology() {
  map<string, U> r;
  for (auto key : {"hw.cachelinesize", "hw.l1dcachesize", "hw.l2cachesize", "hw.nperflevels",
                   "hw.perflevel0.l2cachesize", "hw.perflevel1.l2cachesize"}) {
    U n = 0;
    size_t l = sizeof n;
    if (!sysctlbyname(key, &n, &l, nullptr, 0))
      r[key] = n;
  }
  return r;
}
