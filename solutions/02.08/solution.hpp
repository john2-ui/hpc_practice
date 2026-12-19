#pragma once
#include "experiment.hpp"

U footprint(int blocks, int rounds) {
  U x = 1;
  for (int r = 0; r < rounds; r++) {
    if (blocks == 1) {
      for (int i = 0; i < 256; i++)
        asm volatile("add %0,%0,#1" : "+r"(x));
    } else if (blocks == 16) {
      for (int i = 0; i < 16; i++)
        asm volatile(".rept 16\nadd %0,%0,#1\n.endr" : "+r"(x));
    } else
      asm volatile(".rept 256\nadd %0,%0,#1\n.endr" : "+r"(x));
  }
  return x;
}
