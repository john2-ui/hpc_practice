#pragma once
#include "experiment.hpp"
inline void copy_asm(unsigned char *d, const unsigned char *s, size_t n) {
  while (n >= 16) {
    asm volatile("ldr q0,[%1]\n str q0,[%0]" ::"r"(d), "r"(s) : "v0", "memory");
    s += 16;
    d += 16;
    n -= 16;
  }
  while (n--)
    *d++ = *s++;
}
