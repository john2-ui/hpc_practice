#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(link_sum({1, 3, 5}) == 30);
    W v(32771, 4);
    CHECK(link_sum(v) == 13 * v.size());
    sample("boundary", [&] { return link_sum(v); });
  });
  return status;
}
