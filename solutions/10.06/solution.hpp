#pragma once
#include "experiment.hpp"

pair<D, V> partition_mv(const CSR &a, const D &x, int p, bool by_nnz) {
  valid(p > 0);
  V cuts(p + 1);
  cuts[p] = a.rows;
  for (int i = 1; i < p; i++)
    cuts[i] =
        by_nnz
            ? int(lower_bound(a.ptr.begin(), a.ptr.end(), a.ptr.back() * i / p) - a.ptr.begin())
            : a.rows * i / p;
  V counts(p);
  D y(a.rows);
  workers(p, [&](int t) {
    counts[t] = a.ptr[cuts[t + 1]] - a.ptr[cuts[t]];
    for (int i = cuts[t]; i < cuts[t + 1]; i++)
      for (int k = a.ptr[i]; k < a.ptr[i + 1]; k++)
        y[i] += a.val[k] * x[a.col[k]];
  });
  return {y, counts};
}
