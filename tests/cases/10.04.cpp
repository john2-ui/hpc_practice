#include "solution.hpp"
int main() {
  int status = run([] {
    CSR a{3, 2, {0, 1, 1, 3}, {0, 0, 1}, {2, 1, -1}};
    CHECK(spmv(a, {3, 4}) == D({6, 0, -1}));
    auto b = banded(10003);
    D v(b.cols, 2);
    CHECK(spmv(b, v) == gold_mv(b, v));
    sample("spmv", [&] { return spmv(b, v); });
  });
  return status;
}
