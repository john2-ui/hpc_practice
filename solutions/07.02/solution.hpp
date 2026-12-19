#pragma once
#include "experiment.hpp"

U counters(int p, int gap, int rounds) {
  auto x = make_unique<atomic<U>[]>(p * gap);
  workers(p, [&](int t) {
    for (int i = 0; i < rounds; i++)
      x[t * gap].fetch_add(1, memory_order_relaxed);
  });
  U s = 0;
  for (int i = 0; i < p; i++)
    s += x[i * gap];
  return s;
}
