#pragma once
#include "experiment.hpp"

double quant_dot(const F &x, const F &w, double sx, double sw) {
  valid(sx > 0 && sw > 0 && x.size() == w.size());
  auto q = [](double a, double s) { return int(clamp(round(a / s), -127., 127.)); };
  int64_t sum = 0;
  for (size_t i = 0; i < x.size(); i++)
    sum += q(x[i], sx) * q(w[i], sw);
  return sum * sx * sw;
}
