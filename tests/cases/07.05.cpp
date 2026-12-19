#include "solution.hpp"
int main() {
  int status = run([] {
    V c(512, 12);
    fill_n(c.begin(), 30, 4096);
    for (int m = 0; m < 3; m++)
      for (int b : {1, 16, 128}) {
        auto y = balancing(c, 4, m, b);
        CHECK(y == W(c.begin(), c.end()));
        sample(to_string(m) + "-" + to_string(b), [&] { return balancing(c, 4, m, b); });
      }
  });
  return status;
}
