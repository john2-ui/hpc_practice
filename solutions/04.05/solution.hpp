#pragma once
#include "experiment.hpp"

V slab(int slots, const V &ops) {
  valid(slots >= 1 && slots <= 64);
  U empty = ~U(0) >> (64 - slots), mask = empty;
  V r;
  for (int op : ops) {
    if (op < 0) {
      if (!mask) {
        r.push_back(-1);
        continue;
      }
      int i = countr_zero(mask);
      mask &= mask - 1;
      r.push_back(i);
    } else {
      valid(op < slots && !(mask & (U(1) << op)));
      mask |= U(1) << op;
      if (mask == empty)
        r.push_back(-2);
    }
  }
  return r;
}
