#include "solution.hpp"
int main() {
  int status = run([] {
    V v{257, 1, 256, 0, 3};
    CHECK(radix_pass(v, 0) == V({256, 0, 257, 1, 3}));
    CHECK(radix_pass(v, 8) == V({1, 0, 3, 257, 256}));
    rejects([&] { radix_pass(v, 32); });
    // Additional oracle
    {
      V a = shuffled(9999);
      for (int s : {0, 3, 8, 16, 24}) {
        auto y = a;
        stable_sort(y.begin(), y.end(),
                    [&](int i, int j) { return ((i >> s) & 255) < ((j >> s) & 255); });
        CHECK(radix_pass(a, s) == y);
      }
    }
  });
  return status;
}
