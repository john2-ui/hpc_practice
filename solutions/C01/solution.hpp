#pragma once
#include "experiment.hpp"
struct Evidence {
  vector<Tick> ns;
  double max_error, tolerance;
};
#include "../09.05/solution.hpp"
#include "../09.06/solution.hpp"
#include "../09.09/solution.hpp"
Evidence research(int size, int variant, int reps) {
  valid(size > 0 && variant >= 0 && variant <= 2 && reps > 0);
  int m = size, k = 31, n = 29;
  auto a = signal(m * k), b = signal(k * n);
  auto g = gold_mm(a, b, m, k, n);
  Evidence e{};
  for (int i = 0; i < reps; i++) {
    auto t = now_ns();
    F y = variant == 0   ? ordering(a, b, m, k, n, 0)
          : variant == 1 ? tile_mm(a, b, m, k, n, 16, 16, 16)
                         : neon_mm(a, b, m, k, n);
    escape_value(y);
    e.ns.push_back(now_ns() - t);
    CHECK(y.size() == g.size());
    for (size_t j = 0; j < g.size(); j++)
      e.max_error = max(e.max_error, abs(double(y[j]) - g[j]));
  }
  e.tolerance = 1e-4;
  return e;
}
