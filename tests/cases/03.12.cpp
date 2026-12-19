#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(huge_hint(false) == 2048);
    CHECK(huge_hint(true) == 2048);
  });
  return status;
}
