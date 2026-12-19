#pragma once
#include "experiment.hpp"

F apple_exp(const F &x) {
  F y(x.size());
  int n = x.size();
  if (n)
    vvexpf(y.data(), x.data(), &n);
  return y;
}
