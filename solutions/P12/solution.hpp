#pragma once
#include "../12.04/solution.hpp"
#include "../12.05/solution.hpp"
#include "../12.08/solution.hpp"

// All ranks run the same collective sequence even when a local cache was invalidated.
F engine(const F &a, const F &b, int m, int k, int n, int policy) {
  static map<array<int, 4>, int> cache;
  array<int, 4> key{m, k, n, ranks()};
  double start = MPI_Wtime();
  bool hit = false;
  if (policy < 0) {
    int chosen = 0;
    if (!rank_id() && cache.count(key))
      chosen = cache[key];
    MPI_Bcast(&chosen, 1, MPI_INT, 0, MPI_COMM_WORLD);
    hit = chosen != 0;
    if (!hit)
      chosen = tune({1, 4, 16}, 3, [&](int block) {
        D trials;
        for (int i = 0; i < 3; i++) {
          MPI_Barrier(MPI_COMM_WORLD);
          auto t = MPI_Wtime();
          auto tmp = pipeline_mm(a, b, m, k, n, block);
          trials.push_back(slowest(MPI_Wtime() - t));
        }
        sort(trials.begin(), trials.end());
        return trials[1];
      });
    cache[key] = chosen;
    policy = chosen;
  }
  double launch = MPI_Wtime();
  auto y = policy ? pipeline_mm(a, b, m, k, n, policy) : distributed(a, b, m, k, n);
  auto end = MPI_Wtime();
  auto total = slowest(end - start);
  if (getenv("HPC_TRACE"))
    cout << "rank," << rank_id() << "," << m << "," << k << "," << n << "," << policy << ","
         << hit << "," << launch - start << "," << end - launch << "," << total << endl;
  return y;
}
