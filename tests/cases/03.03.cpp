#include "solution.hpp"
int main() {
  int status = run([] {
    for (int w : {1, 3, 8, 16, 32}) {
      W a(16384 * w);
      iota(a.begin(), a.end(), 0);
      for (int k : {0, w - 1}) {
        CHECK(hot_field(a, w, k) == U(16384) * (16383 * w + 2 * k) / 2);
        sample(to_string(w) + "-" + to_string(k), [&] { return hot_field(a, w, k); });
      }
    }
    // Additional oracle
    {
      rejects([] { hot_field(W{1, 2, 3}, 2, 0); });
      rejects([] { hot_field(W{1, 2}, 2, 2); });
    }
  });
  return status;
}
