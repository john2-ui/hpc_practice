#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(gold_mv(poisson(1), {2}) == D{8});
    CHECK(gold_mv(poisson(3), D(9, 1)) == D({2, 1, 2, 1, 0, 1, 2, 1, 2}));
    auto a = poisson(31);
    CHECK(a.val.size() == 5 * 31 * 31 - 4 * 31);
  });
  return status;
}
