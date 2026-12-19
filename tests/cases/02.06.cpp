#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(filter_sum({-2, 3, 0, 7}, 0) == 10);
    for (int r : {0, 10, 50, 90, 100}) {
      auto x = shuffled(20000);
      for (int &v : x)
        v = v % 100 < r ? 3 : -2;
      for (int m = 0; m < 3; m++) {
        CHECK(filter_sum(x, m) == U(r * 600));
        sample(to_string(r) + "-" + to_string(m), [&] { return filter_sum(x, m); });
      }
    }
    // Additional oracle
    {
      V vals{INT_MIN, 0, 1, -3, INT_MAX};
      for (int op = 0; op < 3; op++)
        CHECK(filter_sum(vals, op) == 2147483648ULL);
    }
  });
  return status;
}
