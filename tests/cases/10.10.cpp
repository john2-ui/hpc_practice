#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = banded(97);
    D one(97, 1), b = gold_mv(a, one);
    auto [x, it, res] = solver(a, b, 1e-9, 100, true);
    CHECK(same(x, one, 1e-7) && it > 0 && res < 1e-6);
    CHECK(get<1>(solver(a, D(97), 1e-9, 20, true)) == 0);
    CHECK(get<2>(solver(a, b, 1e-9, 0, true)) > 0);
    sample("solve", [&] { return solver(a, b, 1e-9, 100, true); });
    // Additional oracle
    {
      CSR d{3, 3, {0, 1, 2, 3}, {0, 1, 2}, {1, 10, 100}};
      auto v = solver(d, {1, 10, 100}, 1e-10, 5, true);
      CHECK(get<1>(v) == 1 && same(get<0>(v), D{1, 1, 1}));
    }
  });
  return status;
}
