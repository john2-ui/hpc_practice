#pragma once
#include "experiment.hpp"

void writes(W &a, int rounds, bool add) {
  for (int r = 0; r < rounds; r++) {
    for (auto &v : a)
      v = add ? v + 1 : U(r + 1);
    escape_value(a);
  }
}
