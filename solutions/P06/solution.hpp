#pragma once
#include "experiment.hpp"

#include "../06.05/solution.hpp"
#include "../06.07/solution.hpp"
#include "../06.09/solution.hpp"
#include "../06.10/solution.hpp"
F mathlib(int op, const F &x, bool fast) {
  if (op == 0)
    return {fast ? dot4(x, x, true) : inner_product(x.begin(), x.end(), x.begin(), 0.f)};
  if (fast && op == 1)
    return reciprocal(x, 2);
  if (fast && op == 2)
    return exp_neon(x);
  if (fast && op == 3)
    return softmax4(x);
  F y = x;
  if (op == 3 && !y.empty()) {
    float m = *max_element(y.begin(), y.end());
    for (auto &v : y)
      v = exp(v - m);
    double s = accumulate(y.begin(), y.end(), 0.);
    for (auto &v : y)
      v /= s;
  } else
    for (float &v : y)
      v = op == 1 ? 1 / v : exp(v);
  return y;
}
