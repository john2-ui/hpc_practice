#include "solution.hpp"
int main(int argc, char **argv) {
  MPI_Init(&argc, &argv);
  int status = run([] {
    CHECK(roof(20, 5, 8, 4) == 10);
    CHECK(roof(20, 5, 64, 4) == 20);
    rejects([] { roof(1, 1, 1, 0); });
    F a = signal(1 << 20), b(a.size());
    double t = sample("copy", [&] {
      copy(a.begin(), a.end(), b.begin());
      return b.data();
    });
    auto p = signal(256 * 256);
    double u = sample("kernel", [&] { return gold_mm(p, p, 256, 256, 256); }, 3);
    cout << roof(2. * 256 * 256 * 256 / u, 8 * a.size() / t, 2. * 256 * 256 * 256,
                 12. * 256 * 256)
         << endl;
  });
  if (status)
    MPI_Abort(MPI_COMM_WORLD, status);
  MPI_Finalize();
  return status;
}
