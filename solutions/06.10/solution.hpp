#pragma once
#include "experiment.hpp"

#include "../06.04/solution.hpp"
F softmax4(const F &x) {
  if (x.empty())
    return {};
  float m = *max_element(x.begin(), x.end());
  F y;
  for (auto v : x)
    y.push_back(exp(v - m));
  float s = horizontal(y);
  for (float &v : y)
    v /= s;
  return y;
}
