#pragma once
#include "experiment.hpp"

Spectrum dft(const Spectrum &x, bool inv) {
  int n = x.size();
  Spectrum y(n);
  for (int k = 0; k < n; k++) {
    for (int j = 0; j < n; j++)
      y[k] += x[j] * polar(1., (inv ? 2 : -2) * pi_hpc * j * k / n);
    if (inv)
      y[k] /= n;
  }
  return y;
}
