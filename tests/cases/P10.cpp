#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {1, 5, 17, 33}) {
      D x(n * n, 1), b(n * n);
      for (int j = 0; j < n * n; j++)
        b[j] = (j < n) + (j >= n * (n - 1)) + (j % n == 0) + (j % n == n - 1);
      for (bool f : {false, true}) {
        auto [z, k, r] = solve_grid(b, n, 1e-9, 500, f);
        CHECK(r < 1e-6 && same(x, z, 1e-6));
        auto failed = solve_grid(b, n, 1e-9, 0, f);
        CHECK(get<2>(failed) > 0);
        if (n > 10)
          sample(to_string(n), [&] { return solve_grid(b, n, 1e-9, 500, f); }, 3);
      }
    }
  });
  return status;
}
