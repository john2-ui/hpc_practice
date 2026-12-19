#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    for (int n : {0, 1, 7, 59}) {
      auto [lo, hi] = shard(n);
      CHECK(lo == n * rank_id() / ranks() && hi == n * (rank_id() + 1) / ranks());
      int local = hi - lo, total;
      MPI_Allreduce(&local, &total, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
      CHECK(total == n);
    }
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
