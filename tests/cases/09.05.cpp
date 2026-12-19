#include "solution.hpp"
int main() {
  int status = run([] {
    for (int mode : {0, 1, 2}) {
      for (auto [m, k, n] :
           vector<array<int, 3>>{{1, 1, 1}, {3, 7, 13}, {9, 4, 5}, {32, 33, 64}, {5, 0, 3}}) {
        auto a = signal(m * k), b = signal(k * n), g = gold_mm(a, b, m, k, n);
        auto f = [&] { return ordering(a, b, m, k, n, mode); };
        CHECK(same(f(), g));
        if (m == 32)
          sample("mm", f);
      }
    }
  });
  return status;
}
