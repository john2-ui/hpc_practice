#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(leaf(nullptr, 0) == 0);
    W a(8193);
    iota(a.begin(), a.end(), U(1));
    for (int n : {1, 2, 33, 8193})
      CHECK(leaf(a.data(), n) == U(n) * (n + 1) / 2);
    sample("leaf", [&] { return leaf(a.data(), a.size()); });
  });
  return status;
}
