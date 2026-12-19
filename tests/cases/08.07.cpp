#include "solution.hpp"
int main() {
  int status = run([] {
    V a{1, 2, 1, 3}, b{1, 1, 1, 2};
    vector<pair<int, int>> g;
    for (int i = 0; i < 4; i++)
      for (int j = 0; j < 4; j++)
        if (a[i] == b[j])
          g.emplace_back(i, j);
    for (int k : {1, 4, 11})
      CHECK(join_ids(a, b, k) == g);
    CHECK(join_ids({}, b, 3).empty());
  });
  return status;
}
