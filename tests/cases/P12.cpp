#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    for (int policy : {0, 3, -1, -1}) {
      for (int m : {1, 7, 32}) {
        int k = 11, n = 17;
        F a, b;
        if (!rank_id()) {
          a = signal(m * k);
          b = signal(k * n);
        }
        double t = MPI_Wtime();
        auto y = engine(a, b, m, k, n, policy);
        auto dt = slowest(MPI_Wtime() - t);
        if (!rank_id()) {
          CHECK(same(y, gold_mm(a, b, m, k, n)));
          cout << m << " " << dt << endl;
        } else
          CHECK(y.empty());
      }
    }
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
