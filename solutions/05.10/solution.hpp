#pragma once
#include "experiment.hpp"

U compiler_case(const V &x) {
  U z = 0;
  for (int v : x)
    z += v > 0 ? U(v) * 3 : 0;
  return z;
}
