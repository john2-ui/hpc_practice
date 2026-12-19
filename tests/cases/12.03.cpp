#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    V all = seq(ranks());
    int v, t;
    MPI_Scatter(all.data(), 1, MPI_INT, &v, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Allreduce(&v, &t, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    CHECK(tree_sum(v) == t);
    CHECK(tree_sum(1) == ranks());
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
