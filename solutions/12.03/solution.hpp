#pragma once
#include "experiment.hpp"

int tree_sum(int v) {
  int r = rank_id(), p = ranks();
  for (int d = 1; d < p; d *= 2) {
    if (r % (2 * d)) {
      MPI_Send(&v, 1, MPI_INT, r - d, 9, MPI_COMM_WORLD);
      break;
    }
    if (r + d < p) {
      int x;
      MPI_Recv(&x, 1, MPI_INT, r + d, 9, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
      v += x;
    }
  }
  MPI_Bcast(&v, 1, MPI_INT, 0, MPI_COMM_WORLD);
  return v;
}
