#include "solution.hpp"
int main() {
  int status = run([] {
    Spectrum table;
    for (int n : {4, 1024, 16}) {
      Spectrum x(n);
      x[1] = 1;
      auto y = planned(x, false, table);
      CHECK(table.size() == x.size());
      CHECK(same(planned(y, true, table), x, 1e-9));
      CHECK(abs(y[1] - polar(1., -2 * pi_hpc / n)) < 1e-9);
      sample("planned", [&] { return planned(x, false, table); });
    }
  });
  return status;
}
