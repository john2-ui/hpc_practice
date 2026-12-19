#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = banded(9999);
    D x(a.rows, 2);
    auto [y, c] = omp_mv(a, x);
    CHECK(y == gold_mv(a, x) && c.size() == x.size());
    for (auto i : set<int>(c.begin(), c.end()))
      cout << i << endl;
  });
  return status;
}
