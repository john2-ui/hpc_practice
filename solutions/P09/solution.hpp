#pragma once
#include "../09.02/solution.hpp"
#include "../09.03/solution.hpp"
#include "../09.10/solution.hpp"
#include "../09.12/solution.hpp"
#include "panels.hpp"
F blas_mm(const F &a, const F &b, int m, int k, int n, int threads) {
  valid(threads > 0);
  if (threads == 1 && n < 4)
    return dispatch_mm(a, b, m, k, n);
  if (threads == 1 && k < 16)
    return asm_mm(a, b, m, k, n);
  F c(m * n);
  RightPanels panels(b, k, n);
  if (threads == 1)
    packed_rows(a, panels, c, 0, m);
  else
    workers(threads,
            [&](int t) { packed_rows(a, panels, c, m * t / threads, m * (t + 1) / threads); });
  return c;
}
