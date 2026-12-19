#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = banded(1001);
    D x(1001, 1);
    for (bool b : {false, true}) {
      auto [y, w] = partition_mv(a, x, 7, b);
      CHECK(y == gold_mv(a, x));
      CHECK(accumulate(w.begin(), w.end(), 0) == a.ptr.back());
    }
    // Additional oracle
    {
      CSR c{4, 7, {0, 0, 0, 0, 7}, seq(7), D(7, 1)};
      for (bool b : {false, true}) {
        auto [z, v] = partition_mv(c, D(7, 1), 6, b);
        CHECK(z == D({0, 0, 0, 7}));
        CHECK(*max_element(v.begin(), v.end()) == 7);
      }
    }
  });
  return status;
}
