#pragma once
#include "experiment.hpp"

size_t find_byte(const unsigned char *p, size_t n, unsigned char target) {
  size_t i = 0;
  for (; i + 16 <= n; i += 16) {
    if (vmaxvq_u8(vceqq_u8(vld1q_u8(p + i), vdupq_n_u8(target))))
      break;
  }
  while (i < n && p[i] != target)
    i++;
  return i;
}
