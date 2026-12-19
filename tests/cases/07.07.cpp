#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(waves(5, {{0, 1}, {0, 2}, {2, 3}, {1, 3}}) == V({0, 1, 1, 2, 0}));
    rejects([] { waves(2, {{0, 1}, {1, 0}}); });
    CHECK(waves(0, {}).empty());
    // Additional oracle
    {
      rejects([] { waves(3, {{1, 3}}); });
      CHECK(waves(6, {{3, 4}, {1, 4}, {2, 3}, {0, 1}, {1, 2}}) == V({0, 1, 2, 3, 4, 0}));
    }
  });
  return status;
}
