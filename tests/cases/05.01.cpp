#include "solution.hpp"
int main() {
  int status = run([] {
    W x(10001);
    iota(x.begin(), x.end(), U(1));
    CHECK(pipeline(x) == 400120008);
    CHECK(pipeline({}) == 0);
    sample("reduce", [&] { return pipeline(x); });
  });
  return status;
}
