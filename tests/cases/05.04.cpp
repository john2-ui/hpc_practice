#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(independent({1, 4, 9}) == F({1, 3, 5}));
    CHECK(independent({}).empty());
    F v = signal(10003);
    sample("diff", [&] { return independent(v); });
    // Additional oracle
    {
      auto x = signal(4003);
      auto y = independent(x);
      CHECK(x.size() == y.size());
      for (int i = 1; i < 4003; i++)
        CHECK(y[i] == x[i] - x[i - 1]);
    }
  });
  return status;
}
