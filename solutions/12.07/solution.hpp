#pragma once
#include "experiment.hpp"

double roof(double gflops, double bandwidth, double flops, double bytes) {
  valid(bytes > 0 && flops >= 0 && bandwidth > 0 && gflops > 0);
  return min(gflops, bandwidth * (flops / bytes));
}
