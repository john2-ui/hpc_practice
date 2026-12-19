#pragma once
#include "experiment.hpp"

U chain(U x, int n) {
  valid(n >= 0);
  for (int i = 0; i < n; i++)
    asm("add %0,%0,#3" : "+r"(x));
  return x;
}
