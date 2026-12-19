#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {1, 3, 64, 8193}) {
      F x = signal(n);
      for (auto &v : x)
        v += 2;
      for (int op = 0; op < 4; op++) {
        auto slow = mathlib(op, x, false);
        auto y = mathlib(op, x, true);
        CHECK(same(y, slow, 2e-4));
        sample(to_string(op), [&] { return mathlib(op, x, true); });
      }
    }
    CHECK(near(mathlib(1, {2}, true)[0], .5));
    // Additional oracle
    {
      auto v = mathlib(3, {1, 2, 3}, true);
      CHECK(v.size() == 3 && near(v[2], 1 / (1 + exp(-1.) + exp(-2.))));
    }
  });
  return status;
}
