#include "solution.hpp"
int main() {
  int status = run([] {
    for (U i = 0; i < 1000; i++)
      CHECK(nested(+[](U x) { return x * 3; }, i) == 3 * i + 1);
    CHECK(nested(+[](U x) { return x * x; }, 4) == 17);
  });
  return status;
}
