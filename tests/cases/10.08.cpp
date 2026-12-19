#include "solution.hpp"
int main() {
  int status = run([] {
    auto [x, k] = jacobi({8}, 1, 1e-9, 10);
    CHECK(x[0] == 2 && k == 1);
    CHECK(jacobi(D(9), 3, 1e-9, 10).second == 0);
    CHECK(jacobi(D(16, 1), 4, 1e-12, 2).second == 2);
  });
  return status;
}
