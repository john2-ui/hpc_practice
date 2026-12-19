#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {0, 1, 3, 4, 33}) {
      auto x = signal(4 * n);
      auto y = split4(x);
      for (int i = 0; i < 4 * n; i++)
        CHECK(y[i % 4 * n + i / 4] == x[i]);
    }
    rejects([] { split4({1}); });
  });
  return status;
}
