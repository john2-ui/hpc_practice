#pragma once
#include "experiment.hpp"

Spectrum apple_fft(Spectrum x) {
  int n = x.size();
  valid(n >= 4 && has_single_bit(unsigned(n)));
  int p = countr_zero(unsigned(n));
  D a, b;
  for (auto v : x) {
    a.push_back(v.real());
    b.push_back(v.imag());
  }
  DSPDoubleSplitComplex z{a.data(), b.data()};
  auto plan = vDSP_create_fftsetupD(p, kFFTRadix2);
  valid(plan != nullptr);
  vDSP_fft_zipD(plan, &z, 1, p, FFT_FORWARD);
  vDSP_destroy_fftsetupD(plan);
  for (int i = 0; i < n; i++)
    x[i] = Z(a[i], b[i]);
  return x;
}
