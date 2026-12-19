#pragma once
#include "experiment.hpp"

V narrow(const V &x) {
  V y;
  size_t i = 0;
  for (; i + 4 <= x.size(); i += 4) {
    auto a = vqrshrn_n_s32(vld1q_s32(x.data() + i), 3);
    int16_t temp[4];
    vst1_s16(temp, a);
    y.insert(y.end(), temp, temp + 4);
  }
  for (; i < x.size(); i++)
    y.push_back(clamp<int64_t>((int64_t(x[i]) + 4) >> 3, -32768, 32767));
  return y;
}
