#pragma once
#include "experiment.hpp"

D budget_probe(int threads) {
  rusage a{}, b{};
  getrusage(RUSAGE_SELF, &a);
  auto t = MPI_Wtime();
  workers(threads, [](int i) {
    for (int j = 0; j < 100000; j++)
      consume(i + j);
  });
  auto elapsed = MPI_Wtime() - t;
  getrusage(RUSAGE_SELF, &b);
  double cpu = (b.ru_utime.tv_sec - a.ru_utime.tv_sec) +
               (b.ru_utime.tv_usec - a.ru_utime.tv_usec) * 1e-6;
  return {elapsed, cpu, slowest(elapsed)};
}
