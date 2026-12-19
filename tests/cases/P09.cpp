#include "solution.hpp"
int main() {
  int status = run([] {
    for (int p : {1, 3}) {
      for (auto [m, k, n] :
           vector<array<int, 3>>{{1, 1, 1}, {3, 7, 13}, {9, 4, 5}, {32, 33, 64}, {5, 0, 3}}) {
        auto a = signal(m * k), b = signal(k * n), g = gold_mm(a, b, m, k, n);
        auto f = [&] { return blas_mm(a, b, m, k, n, p); };
        CHECK(same(f(), g));
        if (m == 32)
          sample("mm", f);
      }
    }
    CHECK(gemv({2, 3}, 1, 2, 2, {1, 2}, false) == F({8}));
    CHECK(level1({1}, {2}, 1, 1, 1, 3).first == F({5}));
    // Additional oracle
    {
      mt19937 g(9);
      for (int i = 0; i < 13; i++) {
        int m = 1 + g() % 41, k = 1 + g() % 57, n = 1 + g() % 35;
        F a = signal(m * k), b = signal(k * n);
        shuffle(a.begin(), a.end(), g);
        auto y = gold_mm(a, b, m, k, n);
        for (int p : {1, 2, 5})
          CHECK(same(blas_mm(a, b, m, k, n, p), y));
      }
    }
  });
  return status;
}
