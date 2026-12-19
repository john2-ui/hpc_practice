#include "solution.hpp"
int main() {
  int status = run([] {
    auto x = signal(131), h = signal(7);
    auto y = direct_conv(x, h);
    for (auto &v : y)
      v = max(0.f, v - .5f);
    CHECK(same(fused_channel(x, h, -.5f), y));
    CHECK(fused_channel({}, {1}, 0).empty());
  });
  return status;
}
