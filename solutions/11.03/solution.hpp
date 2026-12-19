#pragma once
#include "experiment.hpp"

Spectrum planned(Spectrum x, bool inv, Spectrum &cache) {
  if (cache.size() != x.size()) {
    cache.resize(x.size());
    for (size_t k = 0; k < x.size(); k++)
      cache[k] = polar(1., -2 * pi_hpc * k / x.size());
  }
  size_t n = x.size();
  valid(n && has_single_bit(n));
  for (size_t i = 1, j = 0; i < n; i++) {
    size_t bit = n / 2;
    while (j & bit) {
      j ^= bit;
      bit >>= 1;
    }
    j ^= bit;
    if (i < j)
      swap(x[i], x[j]);
  }
  for (size_t width = 2; width <= n; width *= 2) {
    for (size_t base = 0; base < n; base += width)
      for (size_t j = 0; j < width / 2; j++) {
        Z a = x[base + j], b = x[base + j + width / 2] *
                               (inv ? conj(cache[j * n / width]) : cache[j * n / width]);
        x[base + j] = a + b;
        x[base + j + width / 2] = a - b;
      }
  }
  if (inv)
    for (auto &v : x)
      v /= double(n);
  return x;
}
