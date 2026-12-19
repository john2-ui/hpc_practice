#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = signal(262147);
    F b(a.size(), 3), c(a.size());
    for (int j = 0; j < 4; j++) {
      stream_op(c, a, b, j);
      for (size_t i = 0; i < c.size(); i++)
        CHECK(c[i] == (j == 0 ? a[i] : j == 1 ? 2 * a[i] : j == 2 ? a[i] + 3 : a[i] + 6));
      double t = sample(to_string(j), [&] {
        stream_op(c, a, b, j);
        return c.data();
      });
      cout << "GB/s " << 4 * a.size() * (j < 2 ? 2 : 3) / max(1., t) << endl;
    }
  });
  return status;
}
