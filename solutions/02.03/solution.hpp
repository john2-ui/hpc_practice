#pragma once
#include "experiment.hpp"

U unrolled(const W &x, int width) {
  auto f = [&]<int N>() {
    array<U, N> a{};
    size_t i = 0;
    for (; i + N <= x.size(); i += N)
      for (int j = 0; j < N; j++)
        asm("add %0,%0,%1" : "+r"(a[j]) : "r"(x[i + j]));
    return accumulate(x.begin() + i, x.end(), accumulate(a.begin(), a.end(), U{}));
  };
  switch (width) {
  case 1:
    return f.operator()<1>();
  case 4:
    return f.operator()<4>();
  case 16:
    return f.operator()<16>();
  case 32:
    return f.operator()<32>();
  default:
    throw invalid_argument("width");
  }
}
