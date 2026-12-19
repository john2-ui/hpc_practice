#pragma once
#include "experiment.hpp"

V cycle_map(const V &p) {
  V v(p.size(), -1);
  for (size_t i = 0; i < p.size(); i++) {
    valid(unsigned(p[i]) < p.size() && v[p[i]] == -1);
    v[p[i]] = p[(i + 1) % p.size()];
  }
  return v;
}
