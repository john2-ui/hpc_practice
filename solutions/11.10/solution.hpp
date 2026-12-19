#pragma once
#include "experiment.hpp"

Mat attention(const Mat &q, const Mat &k, const Mat &v, const vector<V> &mask) {
  Mat y(q.size(), F(v[0].size()));
  for (size_t i = 0; i < q.size(); i++) {
    D scores(k.size(), -INFINITY);
    double peak = -INFINITY;
    for (size_t j = 0; j < k.size(); j++)
      if (mask[i][j]) {
        scores[j] = inner_product(q[i].begin(), q[i].end(), k[j].begin(), 0.) /
                    sqrt(double(q[i].size()));
        peak = max(peak, scores[j]);
      }
    if (!isfinite(peak))
      continue;
    double z = 0;
    for (double &s : scores) {
      s = exp(s - peak);
      z += s;
    }
    for (size_t j = 0; j < v.size(); j++)
      for (size_t p = 0; p < v[j].size(); p++)
        y[i][p] += scores[j] / z * v[j][p];
  }
  return y;
}
