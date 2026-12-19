#include "solution.hpp"
int main() {
  int status = run([] {
    D x(40009, 0.25);
    for (int p : {1, 3, 5, 8}) {
      CHECK(parallel_sum(x, p) == 10002.25);
      CHECK(parallel_sum({}, p) == 0);
      sample(to_string(p), [&] { return parallel_sum(x, p); });
    }
    // Additional oracle
    {
      D v{1e15, 1, -1e15, 2, 5, 1, -2, 6};
      double ref = parallel_sum(v, 3);
      for (int j = 0; j < 12; j++)
        CHECK(parallel_sum(v, 3) == ref);
    }
  });
  return status;
}
