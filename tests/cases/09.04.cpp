#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(contract_mm({2, 1, 99}, {3, 7, 4, 8}, 1, 2, 1, {5, 9}, 3, 2, 2, 2, 3) == F({35, 9}));
    CHECK(contract_mm({}, {}, 1, 0, 1, {NAN}, 0, 1, 1, 1, 0) == F({0}));
    CHECK(contract_mm({}, {}, 1, 1, 1, {7}, 1, 1, 1, 0, 2) == F({14}));
    // Additional oracle
    {
      F a{2, 3, 99, 4, 5, 99}, b{1, 2, 3, 4}, c(6, -10);
      CHECK(contract_mm(a, b, 2, 2, 2, c, 3, 2, 3, 1, 0) == F({11, 16, -10, 19, 28, -10}));
    }
  });
  return status;
}
