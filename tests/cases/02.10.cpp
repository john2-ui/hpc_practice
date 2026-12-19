#include "solution.hpp"
int main() {
  int status = run([] {
    W v(9999);
    iota(v.begin(), v.end(), 1);
    for (int l : {1, 2, 4, 8}) {
      CHECK(reduction(v, l) == 49995000);
      sample(to_string(l), [&] { return reduction(v, l); });
    }
  });
  return status;
}
