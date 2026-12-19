#pragma once
#include "experiment.hpp"

F materialize(const F &storage, int start, int rows, int cols, int rs, int cs) {
  valid(rows >= 0 && cols >= 0);
  F y;
  for (int i = 0; i < rows; i++)
    for (int j = 0; j < cols; j++) {
      long long idx = start + 1LL * i * rs + 1LL * j * cs;
      valid(idx >= 0 && idx < (long long)storage.size());
      y.push_back(storage[idx]);
    }
  return y;
}
