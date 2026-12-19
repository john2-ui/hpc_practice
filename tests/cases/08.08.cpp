#include "solution.hpp"
int main() {
  int status = run([] {
    auto v = shuffled(100000);
    for (int t : {0, 50000, 99999})
      for (bool f : {false, true}) {
        CHECK(fused_scan(v, t, f) == 10000000000LL - 1LL * t * t);
        sample(to_string(t) + to_string(f), [&] { return fused_scan(v, t, f); });
      }
  });
  return status;
}
