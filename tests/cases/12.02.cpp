#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    for (int n : {1, 1024, 65536, 1048576}) {
      double t = ping(n, 21);
      CHECK(t > 0);
      if (!rank_id())
        cout << n << " " << t << endl;
    }
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
