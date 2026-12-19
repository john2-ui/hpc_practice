#pragma once
#include "experiment.hpp"

U leaf(const U *p, size_t n) {
  U s = 0;
  asm volatile("cbz %2,2f\n1: ldr x9,[%1],#8\nadd %0,%0,x9\nsubs %2,%2,#1\nb.ne 1b\n2:"
               : "+&r"(s), "+&r"(p), "+&r"(n)::"x9", "cc", "memory");
  return s;
}
