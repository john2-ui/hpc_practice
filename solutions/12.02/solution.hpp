#pragma once
#include "experiment.hpp"

double ping(int bytes, int repeats) {
  valid(ranks() == 2 && bytes > 0 && repeats > 0);
  vector<unsigned char> a(bytes, rank_id() ? 0 : 19);
  cpu_set_t c;
  CPU_ZERO(&c);
  sched_getaffinity(0, sizeof c, &c);
  cout << rank_id() << " cpus " << CPU_COUNT(&c) << endl;
  double t = 0;
  for (int i = -5; i < repeats; i++) {
    if (!i)
      t = MPI_Wtime();
    if (rank_id() == 0) {
      MPI_Send(a.data(), bytes, MPI_BYTE, 1, 0, MPI_COMM_WORLD);
      MPI_Recv(a.data(), bytes, MPI_BYTE, 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    } else {
      MPI_Recv(a.data(), bytes, MPI_BYTE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
      MPI_Send(a.data(), bytes, MPI_BYTE, 0, 1, MPI_COMM_WORLD);
    }
  }
  CHECK(a.back() == 19);
  return (MPI_Wtime() - t) / repeats;
}
