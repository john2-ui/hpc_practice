#pragma once
#include "experiment.hpp"

F system_backend(const F &a, const F &b, int m, int k, int n) {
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
  if (rows && n && k)
    cblas_sgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, rows, n, k, 1, local.data(), k,
                B.data(), n, 0, part.data(), n);
  MPI_Gatherv(part.data(), rows * n, MPI_FLOAT, out.data(), cc.data(), cd.data(), MPI_FLOAT, 0,
              MPI_COMM_WORLD);
  return out;
}
