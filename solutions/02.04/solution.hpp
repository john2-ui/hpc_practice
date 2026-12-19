#pragma once
#include "experiment.hpp"

pair<U, double> mix(int n, bool interleave) {
  U a = 1;
  double b = 1;
  auto step = [&] { a = 3 * a + 7; };
  auto fp = [&] { b = fma(b, .99999, .005); };
  if (interleave) {
    for (int i = 0; i < n; i++) {
      step();
      fp();
    }
  } else {
    for (int i = 0; i < n; i++)
      step();
    for (int i = 0; i < n; i++)
      fp();
  }
  return {a, b};
}
