#pragma once
#include "experiment.hpp"

U branch_count(const V &x) {
  U total = 0;
  for (int v : x)
    asm volatile("cbz %w1,1f\n add %0,%0,#1\n1:" : "+r"(total) : "r"(v) : "cc");
  return total;
}
