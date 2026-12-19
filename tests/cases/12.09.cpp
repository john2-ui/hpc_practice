#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    for (int t : {1, 4}) {
      auto r = budget_probe(t);
      CHECK(r.size() == 3 && r[2] >= r[0] && r[1] >= 0);
      cout << rank_id() << " " << r[0] << " " << r[1] << " " << r[2] << endl;
    }
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
