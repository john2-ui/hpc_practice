#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(discard_page(false) == 21);
    CHECK(discard_page(true) == 14);
    for (bool a : {false, true})
      sample(to_string(a), [&] { return discard_page(a); });
  });
  return status;
}
