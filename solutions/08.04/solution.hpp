#pragma once
#include "experiment.hpp"

V radix_pass(const V &x, int shift) {
  valid(shift >= 0 && shift <= 24);
  array<int, 256> count{}, pos{};
  auto digit = [&](int v) { return (unsigned(v) >> shift) & 255; };
  for (int v : x)
    count[digit(v)]++;
  exclusive_scan(count.begin(), count.end(), pos.begin(), 0);
  V y(x.size());
  for (int v : x)
    y[pos[digit(v)]++] = v;
  return y;
}
