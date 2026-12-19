#pragma once
#include "experiment.hpp"

U lookahead(const W &a, const V &idx, size_t d) {
  U z = 0;
  for (size_t i = 0; i < idx.size(); i++) {
    if (d && d < idx.size() - i)
      __builtin_prefetch(&a[idx[i + d]], 0, 1);
    z += a[idx[i]];
  }
  return z;
}
