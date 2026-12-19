#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {1, 5, 101}) {

      D v(n * n);
      iota(v.begin(), v.end(), 1.);
      D gold(v.size());
      for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++) {
          int j = r * n + c;
          gold[j] = 4 * v[j];
          for (auto [dr, dc] : vector<pair<int, int>>{{0, 1}, {0, -1}, {-1, 0}, {1, 0}})
            if (r + dr >= 0 && r + dr < n && c + dc >= 0 && c + dc < n)
              gold[j] -= v[(r + dr) * n + c + dc];
        }
      CHECK(stencil(v, n) == gold);
      sample(to_string(n), [&] { return stencil(v, n); });
    }
  });
  return status;
}
