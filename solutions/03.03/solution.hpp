#pragma once
#include "experiment.hpp"

U hot_field(const W &a, int words, int offset) {
  valid(words > 0 && offset >= 0 && offset < words && a.size() % words == 0);
  U s = 0;
  for (size_t i = offset; i < a.size(); i += words)
    s += a[i];
  return s;
}
