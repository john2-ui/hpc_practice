#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = banded(13);
    D x(13, 2);
    for (int b : {1, 2, 4, 8}) {
      auto [v, k] = blocks_mv(a, x, b);
      CHECK(v == gold_mv(a, x) && k >= int(a.val.size()));
      cout << b << " " << k << endl;
    }
  });
  return status;
}
