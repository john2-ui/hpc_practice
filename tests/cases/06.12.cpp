#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(!neon_ok(0));
    CHECK(neon_ok(HWCAP_ASIMD));
    CHECK(!neon_ok(~U(HWCAP_ASIMD)));
    U h = getauxval(AT_HWCAP);
    cout << "NEON " << neon_ok(h) << endl;
  });
  return status;
}
