#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    for (bool weak : {false, true})
      for (int n : {17, 128}) {
        double t = scaling(n, weak);
        CHECK(t > 0);
        if (!rank_id())
          cout << weak << " " << n << " " << t << endl;
      }
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
