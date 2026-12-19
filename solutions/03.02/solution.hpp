#pragma once
#include "experiment.hpp"

U stride_read(const W &x, size_t stride, size_t count) {
  valid(!x.empty() && has_single_bit(x.size()));
  U a = 0;
  for (size_t i = 0; i < count; i++)
    a += x[(i * stride) & (x.size() - 1)];
  return a;
}
