#include "solution.hpp"
int main() {
  int status = run([] {
    auto r = allocator_trace(64, {17, 20, 1, 0, -1, 2000, -3});
    CHECK(r.failed == 1 && r.peak == 2000 && r.live == 0 && r.largest == 64);
    rejects([] { allocator_trace(32, {4, 0, 0}); });
    for (int span : {1, 8, 32}) {
      V v;
      for (int i = 0; i < 512; i++) {
        v.push_back(i % 75 + 1);
        if (i >= span)
          v.push_back(span - i);
      }
      sample(to_string(span), [&] { return allocator_trace(4096, v); });
    }
    // Additional oracle
    {
      auto z = allocator_trace(128, {1, 32, 64, 0, -2, 17});
      CHECK(z.largest == 48 && z.live == 49);
    }
  });
  return status;
}
