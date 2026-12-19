#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {1, 7, 128, 32768}) {
      auto x = signal(n);
      auto y = apple_exp(x);
      for (int i = 0; i < n; i++)
        CHECK(near(y[i], exp(x[i])));
      sample(to_string(n), [&] { return apple_exp(x); });
    }
  });
  return status;
}
