#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(slab(2, {-1, -1, -1, 0, -1, 1, 0}) == V({0, 1, -1, 0, -2}));
    CHECK(slab(64, V(64, -1)) == seq(64));
    rejects([] { slab(5, {-1, 0, 0}); });
    // Additional oracle
    {
      CHECK(slab(1, {-1, 0, -1, 0}) == V({0, -2, 0, -2}));
      rejects([] { slab(65, {}); });
    }
  });
  return status;
}
