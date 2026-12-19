#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = positive_mask({NAN, -0.f, 2, -1, INFINITY, NAN});
    CHECK(a == F({0, 0, 2, 0, INFINITY, 0}));
    CHECK(!signbit(a[1]));
    // Additional oracle
    {
      CHECK(positive_mask({-INFINITY, 1, -1, NAN, 0, -0.f, 8}) == F({0, 1, 0, 0, 0, 0, 8}));
    }
  });
  return status;
}
