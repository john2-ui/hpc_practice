#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(aligned_slice(3, 5, 8, 13) == 8);
    CHECK(!aligned_slice(3, 6, 8, 13));
    CHECK(!aligned_slice(~U(0), 1, 8, ~U(0)));
    CHECK(!aligned_slice(0, 1, 3, 8));
    for (U i = 0; i < 1024; i++)
      for (U a = 1; a <= 256; a *= 2) {
        auto p = aligned_slice(i, 17, a, 2048);
        CHECK(p && *p % a == 0 && *p >= i && *p - i < a);
      }
  });
  return status;
}
