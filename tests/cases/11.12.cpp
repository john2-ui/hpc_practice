#include "solution.hpp"
int main() {
  int status = run([] {
    auto [v, n] = reuse_slots({{}, {0}, {0}, {1, 2}});
    CHECK(n == 3 && v[3] == v[0] && v[1] != v[2]);
    rejects([] { reuse_slots({{1}, {0}}); });
    CHECK(reuse_slots({}).second == 0);
    auto [slots, total] = plan_unordered({{1, 2}, {3}, {3}, {}});
    CHECK(total == 3 && slots[1] != slots[2] && slots[0] == slots[3]);
    rejects([] { plan_unordered({{1}, {0}}); });
  });
  return status;
}
