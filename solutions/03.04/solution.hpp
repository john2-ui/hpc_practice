#pragma once
#include "experiment.hpp"

U column(const W &a, int base, int pitch, int rows, int repeat) {
  U s = 0;
  for (int r = 0; r < repeat; r++) {
    asm volatile("" ::: "memory");
    for (int i = 0; i < rows; i++)
      s += a[base + i * pitch];
  }
  return s;
}
