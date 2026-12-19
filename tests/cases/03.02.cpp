#include "solution.hpp"
int main() {
  int status = run([] {
    W x(1 << 18);
    iota(x.begin(), x.end(), 0);
    for (U s : {1, 2, 7, 64, 512}) {
      U g = 0;
      for (int i = 0; i < 10000; i++)
        g += i * s % x.size();
      CHECK(stride_read(x, s, 10000) == g);
      sample(to_string(s), [&] { return stride_read(x, s, 1 << 19); });
    }
    // Additional oracle
    {
      rejects([] { stride_read({1, 2, 3}, 1, 3); });
      CHECK(stride_read({2, 9}, 0, 11) == 22);
    }
  });
  return status;
}
