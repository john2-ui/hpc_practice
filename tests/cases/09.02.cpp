#include "solution.hpp"
int main() {
  int status = run([] {
    auto [v, t] = level1({1, 9, 2}, {3, 8, 4}, 2, 2, 2, 3);
    CHECK(v == F({6, 8, 10}) && t == 11);
    CHECK(level1({}, {}, 0, 1, 1, 1).second == 0);
    rejects([] { level1({}, {}, 0, 0, 1, 1); });
  });
  return status;
}
