#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {0, 1, 128, 4096, 65536}) {
      CHECK(chain(7, n) == 7 + U(3) * n);
      sample(to_string(n), [&] { return chain(7, n); });
    }
    CHECK(chain(~U(0), 1) == 2);
    rejects([] { chain(0, -1); });
    // Additional oracle
    {
      mt19937_64 rng(2);
      for (int i = 0; i < 200; i++) {
        U seed = rng();
        int n = rng() % 4096;
        CHECK(chain(seed, n) == seed + 3 * n);
      }
    }
  });
  return status;
}
