#pragma once
#include "experiment.hpp"

F split4(const F &x) {
  valid(x.size() % 4 == 0);
  int n = x.size() / 4;
  F y(x.size());
  int i = 0;
  for (; i + 4 <= n; i += 4) {
    auto t = vld4q_f32(x.data() + 4 * i);
    for (int j = 0; j < 4; j++)
      vst1q_f32(y.data() + j * n + i, t.val[j]);
  }
  for (; i < n; i++)
    for (int j = 0; j < 4; j++)
      y[j * n + i] = x[i * 4 + j];
  return y;
}
