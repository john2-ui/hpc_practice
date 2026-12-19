#include "solution.hpp"
int main() {
  int status = run([] {
    V a(65536);
    fill_n(a.begin(), 32768, 1);
    for (int mode = 0; mode < 3; mode++) {
      if (mode == 1)
        for (int i = 0; i < 65536; i++)
          a[i] = i % 2;
      if (mode == 2) {
        mt19937 g(42);
        shuffle(a.begin(), a.end(), g);
      }
      CHECK(branch_count(a) == 32768);
      sample(to_string(mode), [&] { return branch_count(a); });
    }
    CHECK(branch_count({-1, 0, 9}) == 2);
  });
  return status;
}
