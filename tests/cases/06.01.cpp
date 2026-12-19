#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n = 0; n < 34; n++) {
      auto x = signal(n);
      F b(n, 3);
      auto y = vec_add(x, b);
      CHECK(int(y.size()) == n);
      for (int i = 0; i < n; i++)
        CHECK(y[i] == x[i] + 3);
    }
    auto a = signal(65539);
    sample("vadd", [&] { return vec_add(a, a); });
  });
  return status;
}
