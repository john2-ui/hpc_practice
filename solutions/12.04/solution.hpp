#pragma once
#include "experiment.hpp"

F distributed(const F &a, const F &b, int m, int k, int n) {
  int r = rank_id(), p = ranks(), rows = m * (r + 1) / p - m * r / p;
  V ac(p), ad(p), cc(p), cd(p);
  for (int i = 0; i < p; i++) {
    int start = m * i / p, s = m * (i + 1) / p - start;
    ac[i] = s * k;
    ad[i] = start * k;
    cc[i] = s * n;
    cd[i] = start * n;
  }
  F local(rows * k), part(rows * n), out(r == 0 ? m * n : 0);
  MPI_Scatterv(a.data(), ac.data(), ad.data(), MPI_FLOAT, local.data(), rows * k, MPI_FLOAT, 0,
               MPI_COMM_WORLD);
  F B(k * n);
  if (!r)
    B = b;
  MPI_Bcast(B.data(), k * n, MPI_FLOAT, 0, MPI_COMM_WORLD);
  for (int i = 0; i < rows; i++)
    for (int t = 0; t < k; t++)
      for (int j = 0; j < n; j++)
        part[i * n + j] += local[i * k + t] * B[t * n + j];
  MPI_Gatherv(part.data(), rows * n, MPI_FLOAT, out.data(), cc.data(), cd.data(), MPI_FLOAT, 0,
              MPI_COMM_WORLD);
  return out;
}
