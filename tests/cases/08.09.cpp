#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = shuffled(65536);
    CHECK(sampled(a, false) == 4294967196LL);
    for (bool b : {false, true})
      sample(to_string(b), [&] { return sampled(a, b); }, 40);
  });
  return status;
}
