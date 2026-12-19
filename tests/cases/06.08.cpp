#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = signal(8195);
    for (bool t : {true, false}) {
      auto y = poly(a, t);
      for (size_t i = 0; i < a.size(); i++) {
        double v = a[i];
        CHECK(near(y[i], 1 + 2 * v + 3 * v * v + 4 * v * v * v));
      }
      sample(to_string(t), [&] { return poly(a, t); });
    }
  });
  return status;
}
