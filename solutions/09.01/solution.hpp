#pragma once
#include "experiment.hpp"

double sum_method(const D &x, int method) {
  if (!method)
    return accumulate(x.begin(), x.end(), 0.);
  if (method == 1) {
    D y = x;
    for (size_t d = 1; d < y.size(); d *= 2)
      for (size_t i = 0; i + d < y.size(); i += 2 * d)
        y[i] += y[i + d];
    return y.empty() ? 0 : y[0];
  }
  double s = 0, c = 0;
  for (double v : x) {
    double t = s + v;
    c += abs(s) >= abs(v) ? (s - t) + v : (v - t) + s;
    s = t;
  }
  return s + c;
}
