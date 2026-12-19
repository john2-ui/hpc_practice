#pragma once
#include "experiment.hpp"

#include "../11.02/solution.hpp"
F spectral(const F &a, const F &b) {
  if (a.empty() || b.empty())
    return {};
  size_t n = bit_ceil(a.size() + b.size() - 1);
  Spectrum x(n), y(n);
  copy(a.begin(), a.end(), x.begin());
  copy(b.begin(), b.end(), y.begin());
  x = fft(x, false);
  y = fft(y, false);
  for (size_t i = 0; i < n; i++)
    x[i] *= y[i];
  x = fft(x, true);
  F r(a.size() + b.size() - 1);
  for (size_t i = 0; i < r.size(); i++)
    r[i] = float(x[i].real());
  return r;
}
