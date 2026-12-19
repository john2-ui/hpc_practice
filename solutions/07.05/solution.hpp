#pragma once
#include "experiment.hpp"

W balancing(const V &cost, int p, int mode, int chunk) {
  valid(chunk > 0 && p > 0);
  W y(cost.size());
  auto task = [&](int i) {
    U v = 0;
    for (int j = 0; j < cost[i]; j++)
      asm volatile("add %0,%0,#1" : "+r"(v));
    y[i] = v;
  };
  atomic<int> cursor = 0;
  if (mode < 2)
    workers(p, [&](int t) {
      if (!mode) {
        for (int i = int(cost.size()) * t / p; i < int(cost.size()) * (t + 1) / p; i++)
          task(i);
      } else
        for (int b; (b = cursor.fetch_add(chunk)) < int(cost.size());)
          for (int i = b; i < min(b + chunk, int(cost.size())); i++)
            task(i);
    });
  else {
#pragma omp parallel for num_threads(p) schedule(dynamic, chunk)
    for (int i = 0; i < int(cost.size()); i++)
      task(i);
  }
  return y;
}
