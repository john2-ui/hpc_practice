#pragma once
#include "experiment.hpp"

#include "../09.08/solution.hpp"
#include "../09.09/solution.hpp"
#include "../09.06/solution.hpp"
F dispatch_mm(const F &a, const F &b, int m, int k, int n) {
  if (n < 4 || m * k * n < 4096)
    return register_mm(a, b, m, k, n);
  if (n >= 32)
    return neon_mm(a, b, m, k, n);
  return tile_mm(a, b, m, k, n, 16, 32, 16);
}
