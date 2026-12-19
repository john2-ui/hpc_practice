#pragma once
#include "experiment.hpp"

V select_rows(const V &x, int threshold, bool bitmap) {
  V y;
  if (bitmap) {
    W bits((x.size() + 63) / 64);
    for (size_t i = 0; i < x.size(); i++)
      if (x[i] >= threshold)
        bits[i / 64] |= U(1) << (i % 64);
    for (int i = 0; i < int(bits.size()); i++)
      while (bits[i]) {
        y.push_back(64 * i + countr_zero(bits[i]));
        bits[i] &= bits[i] - 1;
      }
  } else
    for (int i = 0; i < int(x.size()); i++)
      if (x[i] >= threshold)
        y.push_back(i);
  return y;
}
