#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(softmax4({}).empty());
    for (auto x : {signal(129), F{1000, -2000, 1000}}) {
      auto y = softmax4(x);
      CHECK(near(accumulate(y.begin(), y.end(), 0.), 1));
      CHECK(all_of(y.begin(), y.end(), [](float v) { return v >= 0 && v <= 1; }));
    }
    CHECK(softmax4({1, 1}) == F({.5, .5}));
    // Additional oracle
    {
      CHECK(same(softmax4({1000, -2000, 1000}), F{.5, 0, .5}));
      auto x = signal(99);
      auto y = softmax4(x);
      for (auto &v : x)
        v += 64;
      CHECK(same(y, softmax4(x)));
    }
  });
  return status;
}
