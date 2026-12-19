#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(tracked(5) == W({5, 2, 0}));
    CHECK(tracked(0) == W({0, 0, 0}));
    sample("alloc", [] { return tracked(1024); });
  });
  return status;
}
