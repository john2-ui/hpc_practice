#include "solution.hpp"
int main() {
  int status = run([] {
    V x{INT_MIN, 4, -7, 4, INT_MAX, 0};
    auto v = shuffled(50000);
    x.insert(x.end(), v.begin(), v.end());
    auto g = x;
    stable_sort(g.begin(), g.end());
    CHECK(radix_sort(x) == g);
    sample("sort", [&] { return radix_sort(x); });
  });
  return status;
}
