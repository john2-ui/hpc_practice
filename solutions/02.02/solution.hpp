#pragma once
#include "experiment.hpp"

U streams(int n, int lanes) {
  valid(n >= 0 && lanes > 0 && lanes <= 8 && n % lanes == 0);
  U a[8]{};
  auto f = [&a, n]<int L>() {
    for (int i = 0; i < n; i += L)
      for (int j = 0; j < L; j++)
        asm("add %0,%0,#3" : "+r"(a[j]));
  };
  switch (lanes) {
  case 1:
    f.operator()<1>();
    break;
  case 2:
    f.operator()<2>();
    break;
  case 4:
    f.operator()<4>();
    break;
  case 8:
    f.operator()<8>();
    break;
  default:
    valid(false);
  }
  return accumulate(a, a + 8, U{});
}
