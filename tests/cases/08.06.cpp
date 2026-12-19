#include "solution.hpp"
int main() {
  int status = run([] {
    vector<Row> v{{0, 3, true}, {8, 7, false}, {0, -1, true}};
    for (int i = 1; i <= 128; i++)
      v.push_back({-i * 8, i, true});
    auto a = aggregate(v);
    CHECK(a.size() == 129 && a[0] == 2 && a[-1024] == 128);
    CHECK(aggregate({}).empty());
    // Additional oracle
    {
      auto sums = aggregate({{-1, INT_MAX, true}, {-1, INT_MAX, true}, {0, 0, true}});
      CHECK(sums.size() == 2 && sums.at(-1) == 4294967294LL);
    }
  });
  return status;
}
