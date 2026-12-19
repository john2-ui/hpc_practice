#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = assemble(4, 3, {{2, 1, 2}, {0, 2, 3}, {2, 1, 4}, {0, 0, 1}, {0, 0, -1}});
    CHECK(a.ptr == V({0, 1, 1, 2, 2}) && a.col == V({2, 1}) && a.val == D({3, 6}));
    rejects([] { assemble(1, 2, {{1, 0, 0}}); });
    // Additional oracle
    {
      auto b = assemble(3, 2, {{0, 1, 3}, {0, 1, -3}});
      CHECK(b.ptr == V({0, 0, 0, 0}) && b.val.empty());
    }
  });
  return status;
}
