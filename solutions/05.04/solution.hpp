#pragma once
#include "experiment.hpp"

F independent(const F &x) {
  F y(x.size());
  if (!x.empty())
    y[0] = x[0];
  for (size_t i = 1; i < x.size(); i++)
    y[i] = x[i] - x[i - 1];
  return y;
}
