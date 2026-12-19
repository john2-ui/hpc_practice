#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(mac_entry(42) == 47);
    CHECK(mac_entry(~U(0)) == 4);
  });
  return status;
}
