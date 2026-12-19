#pragma once
#include "experiment.hpp"

V split_jobs(int n, int p) {
  valid(n >= 0 && p > 0);
  V owner(n, -1);
  workers(p, [&](int t) {
    for (int i = n * t / p; i < n * (t + 1) / p; i++)
      owner[i] = t;
  });
  return owner;
}
