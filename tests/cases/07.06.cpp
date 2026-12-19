#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {0, 1, 5000}) {
      auto [x, k] = steal(n, 4);
      CHECK(k >= 0 && k <= n);
      auto g = seq(n);
      for (auto &i : g)
        i++;
      CHECK(x == g);
    }
    CHECK(steal(30, 1).second == 0);
  });
  return status;
}
