#pragma once
#include "experiment.hpp"

void byte_copy(unsigned char *d, const unsigned char *s, size_t n) {
  while (n && uintptr_t(d) % 16) {
    *d++ = *s++;
    n--;
  }
  while (n >= 16) {
    vst1q_u8(d, vld1q_u8(s));
    d += 16;
    s += 16;
    n -= 16;
  }
  while (n--)
    *d++ = *s++;
}
