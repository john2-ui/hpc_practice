#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(spectral({}, {1}).empty());
    for (int n : {1, 7, 127, 129}) {
      auto a = signal(n), b = signal(9);
      CHECK(same(spectral(a, b), direct_conv(a, b)));
      sample(to_string(n), [&] { return spectral(a, b); });
    }
  });
  return status;
}
