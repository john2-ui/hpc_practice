#pragma once
#include "experiment.hpp"

U reduction(const W &v, int lanes) {
  array<U, 8> a{};
  for (size_t i = 0; i < v.size(); i++)
    a[i % lanes] += v[i];
  return accumulate(a.begin(), a.end(), U{});
}
