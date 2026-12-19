#pragma once
#include "experiment.hpp"

CSR transpose_sparse(const CSR &a) {
  CSR b{a.cols, a.rows, V(a.cols + 1), V(a.val.size()), D(a.val.size())};
  for (int c : a.col)
    b.ptr[c + 1]++;
  partial_sum(b.ptr.begin(), b.ptr.end(), b.ptr.begin());
  V next = b.ptr;
  for (int i = 0; i < a.rows; i++)
    for (int k = a.ptr[i]; k < a.ptr[i + 1]; k++) {
      int p = next[a.col[k]]++;
      b.col[p] = i;
      b.val[p] = a.val[k];
    }
  return b;
}
