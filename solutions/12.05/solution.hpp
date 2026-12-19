#pragma once
#include "experiment.hpp"

F pipeline_mm(const F &a, const F &b, int m, int k, int n, int block) {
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
  valid(block > 0);
  F buf[2] = {F(block * n), F(block * n)};
  MPI_Request req[2] = {MPI_REQUEST_NULL, MPI_REQUEST_NULL};
  auto post = [&](int start, int slot) {
    int len = min(k - start, block) * n;
    if (!r)
      copy_n(b.data() + start * n, len, buf[slot].data());
    MPI_Ibcast(buf[slot].data(), len, MPI_FLOAT, 0, MPI_COMM_WORLD, &req[slot]);
  };
  if (k)
    post(0, 0);
  for (int t = 0, s = 0; t < k; t += block, s ^= 1) {
    MPI_Wait(&req[s], MPI_STATUS_IGNORE);
    if (t + block < k)
      post(t + block, s ^ 1);
    for (int i = 0; i < rows; i++)
      for (int u = 0; u < min(k - t, block); u++)
        for (int j = 0; j < n; j++)
          part[i * n + j] += local[i * k + t + u] * buf[s][u * n + j];
  }
  MPI_Gatherv(part.data(), rows * n, MPI_FLOAT, out.data(), cc.data(), cd.data(), MPI_FLOAT, 0,
              MPI_COMM_WORLD);
  return out;
}
