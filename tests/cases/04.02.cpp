#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(arena(9, {2, 0, 3, 0, 5, -1, 4, -1, 7}) == V({0, 2, -1, 5, 2}));
    rejects([] { arena(1, {-1}); });
    V ops;
    for (int i = 0; i < 5000; i++)
      ops.insert(ops.end(), {0, 4, 8, -1});
    sample("arena", [&] { return arena(32, ops); });
    // Additional oracle
    {
      CHECK(arena(0, {1, 0, 3, -1}) == V({-1, -1}));
      CHECK(arena(10, {4, 0, 6, -1, 6}) == V({0, 4, 4}));
    }
  });
  return status;
}
