#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    int calls = 0;
    auto pick = tune({2, 2, 4, 8, 16}, 3, [&](int k) {
      calls++;
      return double(abs(k - 8) + rank_id());
    });
    CHECK(pick == 8 && calls == 3);
    rejects([] { tune({}, 1, [](int) { return 0.; }); });
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
