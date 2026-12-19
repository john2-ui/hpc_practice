#pragma once
#include "experiment.hpp"
struct RightPanels {
  int depth, cols;
  F values;
  RightPanels(const F &b, int k, int n)
      : depth(k), cols(n), values(size_t((n + 3) / 4) * k * 4) {
    for (int j = 0; j < n; j++)
      for (int t = 0; t < k; t++)
        values[(j / 4 * k + t) * 4 + j % 4] = b[t * n + j];
  }
};
inline void packed_rows(const F &a, const RightPanels &b, F &c, int first, int end) {
  int n = b.cols, k = b.depth;
  F left(2 * k);
  for (int i = first; i < end; i += 2) {
    // K-major pairs: each step feeds the two accumulators from the same B vector.
    for (int t = 0; t < k; t++) {
      left[t * 2] = a[i * k + t];
      left[t * 2 + 1] = i + 1 < end ? a[(i + 1) * k + t] : 0;
    }
    for (int j = 0; j < n; j += 4) {
      auto lo = vdupq_n_f32(0), hi = lo;
      for (int t = 0; t < k; t++) {
        auto v = vld1q_f32(b.values.data() + (j / 4 * k + t) * 4);
        auto av = vld1_f32(&left[t * 2]);
        lo = vfmaq_lane_f32(lo, v, av, 0);
        hi = vfmaq_lane_f32(hi, v, av, 1);
      }
      float tmp[8];
      vst1q_f32(tmp, lo);
      vst1q_f32(tmp + 4, hi);
      for (int r = 0; r < 2 && i + r < end; r++)
        copy_n(tmp + r * 4, min(4, n - j), c.begin() + (i + r) * n + j);
    }
  }
}
