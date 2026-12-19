#include "solution.hpp"
int main() {
  int status = run([] {
    F x{.125f, 1, 3, 99, 5};
    for (int s : {0, 1, 2}) {
      auto r = reciprocal(x, s);
      for (int i = 0; i < 5; i++)
        CHECK(abs(x[i] * r[i] - 1) < (s == 2 ? 1e-5 : .01));
    }
    // Additional oracle
    {
      F a;
      for (int i = -7; i <= 7; i++)
        for (int j = 0; j < 100; j++)
          a.push_back(exp2f(i) * (1 + .001f * j));
      auto y = reciprocal(a, 2);
      CHECK(y.size() == a.size());
      for (size_t i = 0; i < y.size(); i++)
        CHECK(abs(a[i] * y[i] - 1) < 2e-6f);
    }
  });
  return status;
}
