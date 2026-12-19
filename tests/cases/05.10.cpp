#include "solution.hpp"
int main() {
  int status = run([] {
    V v = seq(5001);
    for (auto &x : v)
      x -= 2500;
    CHECK(compiler_case(v) == U(3) * 2500 * 2501 / 2);
    sample("positive", [&] { return compiler_case(v); });
  });
  return status;
}
