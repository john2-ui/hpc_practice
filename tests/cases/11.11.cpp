#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(near(quant_dot({1, 2}, {-1, 3}, .5, .25), 5));
    CHECK(quant_dot({999}, {-999}, 1, 1) == -16129);
    rejects([] { quant_dot({}, {}, 0, 1); });
    // Additional oracle
    {
      CHECK(quant_dot({.25f, -.25f}, {1, -1}, .5, 1) == 1);
      CHECK(quant_dot(F(150000, 127), F(150000, 127), 1, 1) == 2419350000.);
    }
  });
  return status;
}
