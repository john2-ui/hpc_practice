#pragma once
#include "experiment.hpp"

V size_bins(const V &requests) {
  V r;
  for (int n : requests) {
    valid(n > 0);
    r.push_back(n > 4096 ? n : int(bit_ceil(unsigned(max(16, n)))));
  }
  return r;
}
