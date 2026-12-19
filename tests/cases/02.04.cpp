#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(mix(1, true).first == 10);
    CHECK(near(mix(1, true).second, 1.00499));
    CHECK(mix(5001, false) == mix(5001, true));
    for (bool b : {false, true})
      sample(to_string(b), [&] { return mix(50001, b); });
    // Additional oracle
    {
      double g = 1;
      U u = 1;
      for (int i = 0; i < 30; i++) {
        auto [x, y] = mix(i, true);
        CHECK(x == u && near(y, g, 1e-12));
        u = u * 3 + 7;
        g = fma(g, .99999, .005);
      }
    }
  });
  return status;
}
