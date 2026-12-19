#pragma once
#include "experiment.hpp"

pair<F, float> level1(const F &x, F y, int n, int sx, int sy, float alpha) {
  valid(sx > 0 && sy > 0 && n >= 0);
  float sum = 0;
  for (int i = 0; i < n; i++) {
    sum += x.at(i * sx) * y.at(i * sy);
    y[i * sy] += alpha * x[i * sx];
  }
  return {y, sum};
}
