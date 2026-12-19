#pragma once
#include "experiment.hpp"

void move_bytes(unsigned char *d, const unsigned char *s, size_t n) {
  if (uintptr_t(d) > uintptr_t(s)) {
    while (n) {
      --n;
      d[n] = s[n];
    }
  } else
    for (size_t i = 0; i < n; i++)
      d[i] = s[i];
}
