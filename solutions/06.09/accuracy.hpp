#pragma once
#include "experiment.hpp"
inline F exp_neon(const F &x) {
  F r(x.size());
  size_t i = 0;
  for (; i + 4 <= x.size(); i += 4) {
    auto a = vld1q_f32(&x[i]);
    auto k = vrndnq_f32(vmulq_n_f32(a, 1.4426950408889634f));
    auto t = vfmsq_n_f32(a, k, 0.693145751953125f);
    t = vfmsq_n_f32(t, k, 1.428606765330187e-6f);
    auto v = vdupq_n_f32(1);
    for (int j = 8; j > 0; j--)
      v = vfmaq_f32(vdupq_n_f32(1), vmulq_n_f32(t, 1.f / j), v);
    auto power = vshlq_n_s32(vaddq_s32(vcvtq_s32_f32(k), vdupq_n_s32(127)), 23);
    vst1q_f32(&r[i], vmulq_f32(v, vreinterpretq_f32_s32(power)));
  }
  for (; i < x.size(); i++)
    r[i] = exp(x[i]);
  return r;
}
