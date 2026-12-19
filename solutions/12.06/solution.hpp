#pragma once
#include "experiment.hpp"

#include "../12.04/solution.hpp"
double scaling(int base, bool weak) {
  int m = base * (weak ? ranks() : 1), k = 64, n = 48;
  F a, b;
  if (!rank_id()) {
    a = signal(m * k);
    b = signal(k * n);
  }
  MPI_Barrier(MPI_COMM_WORLD);
  double t = MPI_Wtime();
  auto y = distributed(a, b, m, k, n);
  double dt = slowest(MPI_Wtime() - t);
  if (!rank_id())
    CHECK(same(y, gold_mm(a, b, m, k, n)));
  return dt;
}
