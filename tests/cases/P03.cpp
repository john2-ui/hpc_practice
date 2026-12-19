#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(knees({1, 1, 3, 3, 3, 7, 7}, 1.8) == V({2, 5}));
    CHECK(knees({1, 1, 8, 1, 1}, 2).empty());
    CHECK(knees({1, 1.1, .9, 1.2}, 2).empty());
    auto r = profile_memory(1 << 20);
    CHECK(r.size() >= 5);
    D y;
    for (auto m : r) {
      CHECK(m.bytes <= 1 << 20 && m.latency > 0 && m.bandwidth > 0);
      cout << m.bytes << "," << m.latency << "," << m.bandwidth << endl;
      y.push_back(m.latency);
    }
    for (int k : knees(y, 1.5))
      cout << "candidate " << k << endl;
  });
  return status;
}
