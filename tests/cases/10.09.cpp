#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = banded(97);
    D one(97, 1), b = gold_mv(a, one);
    auto [x, it, res] = solver(a, b, 1e-9, 100, false);
    CHECK(same(x, one, 1e-7) && it > 0 && res < 1e-6);
    CHECK(get<1>(solver(a, D(97), 1e-9, 20, false)) == 0);
    CHECK(get<2>(solver(a, b, 1e-9, 0, false)) > 0);
    sample("solve", [&] { return solver(a, b, 1e-9, 100, false); });
    // Additional oracle
    {
      CSR bad{1, 1, {0, 1}, {0}, {-1}};
      rejects([&] { solver(bad, {1}, 1e-9, 3, false); });
    }
  });
  return status;
}
