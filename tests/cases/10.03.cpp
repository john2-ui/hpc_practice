#include "solution.hpp"
int main() {
  int status = run([] {
    CSR a{2, 3, {0, 2, 3}, {0, 2, 1}, {2, 4, 7}};
    auto t = transpose_sparse(a);
    D x{1, 2, 3}, y{2, 3};
    CHECK(gold_mv(t, y) == D({4, 21, 8}));
    CHECK(dotd(gold_mv(a, x), y) == dotd(x, gold_mv(t, y)));
    CHECK(transpose_sparse(t).ptr == a.ptr);
  });
  return status;
}
