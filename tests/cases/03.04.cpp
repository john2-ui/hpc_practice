#include "solution.hpp"
int main() {
  int status = run([] {
    W a(1024 * 256 + 4096, 1);
    for (int p : {512, 513, 520, 1024})
      for (int b : {0, 7, 31}) {
        CHECK(column(a, b, p, 256, 8) == 2048);
        sample(to_string(p) + "-" + to_string(b), [&] { return column(a, b, p, 256, 128); });
      }
    // Additional oracle
    {
      W a(317);
      iota(a.begin(), a.end(), U{1});
      CHECK(column(a, 3, 7, 10, 2) == 710);
    }
  });
  return status;
}
