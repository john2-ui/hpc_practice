#pragma once
#include "experiment.hpp"

#include "../10.07/solution.hpp"
pair<D, int> jacobi(const D &b, int n, double eps, int limit) {
  D x(n * n), next = x;
  int k = 0;
  while (k < limit) {
    auto ax = stencil(x, n);
    double norm = 0;
    for (int i = 0; i < n * n; i++) {
      double d = b[i] - ax[i];
      norm += d * d;
      next[i] = x[i] + d / 4;
    }
    if (sqrt(norm) <= eps)
      break;
    x.swap(next);
    k++;
  }
  return {x, k};
}
