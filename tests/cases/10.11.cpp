#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(axpy_system({1, 2}, {3, 4}, 2) == D({7, 10}));
    D y(50000, 1), x(y.size(), 3);
    sample("axpy", [&] { return axpy_system(y, x, .25); });
  });
  return status;
}
