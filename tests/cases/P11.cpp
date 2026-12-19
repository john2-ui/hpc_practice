#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {3, 17, 512}) {
      auto x = signal(n), h = signal(9);
      auto y = direct_conv(x, h);
      double s = 0;
      for (auto v : y)
        s += max(v + .25f, 0.f);
      float g = s / y.size();
      for (int m = 0; m < 4; m++) {
        CHECK(same(inference(x, h, m), F{g, 1 - 2 * g}, 1e-4));
        sample(to_string(m), [&] { return inference(x, h, m); }, 3);
      }
    }
    // Additional oracle
    {
      F a{.12f, -.83f, .49f}, h{.6f, -.5f};
      auto ref = inference(a, h, 0);
      for (int i : {1, 2})
        CHECK(same(inference(a, h, i), ref));
      CHECK(same(inference(a, h, 3), ref, .04));
    }
  });
  return status;
}
