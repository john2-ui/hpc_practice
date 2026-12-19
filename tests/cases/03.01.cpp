#include "solution.hpp"
int main() {
  int status = run([] {
    rejects([] { cycle_map({1, 1}); });
    for (int n : {256, 4096, 65536, 1048576}) {
      auto p = shuffled(n), a = cycle_map(p);
      int h = p[0];
      for (int i = 0; i < n; i++) {
        CHECK(h == p[i]);
        h = a[h];
      }
      CHECK(h == p[0]);
      sample(to_string(n), [&] {
        int j = h;
        for (int k = 0; k < n; k++)
          j = a[j];
        return j;
      });
    }
  });
  return status;
}
