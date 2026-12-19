#pragma once
#include "experiment.hpp"

F exp_scalar(const F &x) {
  F y;
  for (float a : x) {
    valid(abs(a) <= 80);
    int k = lrint(a * 1.4426950408889634);
    double t = a - k * .6931471805599453;
    double p = 1;
    for (int j = 8; j > 0; j--)
      p = 1 + t * p / j;
    y.push_back(ldexp(p, k));
  }
  return y;
}
#include "accuracy.hpp"
F exp_range(const F &x) {
  for (float a : x)
    valid(abs(a) <= 80);
  return exp_neon(x);
}
