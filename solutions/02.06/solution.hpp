#pragma once
#include "experiment.hpp"

U filter_sum(const V &x, int mode) {
  U s = 0;
  for (int i : x) {
    U v = i;
    if (mode == 0)
      asm volatile("cmp %w1,#0\n b.le 1f\n add %0,%0,%1\n1:" : "+r"(s) : "r"(v) : "cc");
    else if (mode == 1)
      s += v & -U(i > 0);
    else
      s += i > 0 ? v : 0;
  }
  return s;
}
