#include "solution.hpp"
int main() {
  int status = run([] {
    F a{0, 1, 2, 3, 4, 5};
    CHECK(materialize(a, 0, 3, 2, 1, 3) == F({0, 3, 1, 4, 2, 5}));
    CHECK(materialize(a, 4, 1, 3, 0, -2) == F({4, 2, 0}));
    rejects([&] { materialize(a, 4, 2, 2, 2, 1); });
  });
  return status;
}
