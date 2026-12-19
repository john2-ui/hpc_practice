#include "solution.hpp"
int main() {
  int status = run([] {
    F x{1, 2, 3, 4};
    scaled_copy(x.data() + 1, x.data(), 3, true);
    CHECK(x == F({1, 2, 4, 6}));
    x = signal(4097);
    F y(x.size());
    for (bool b : {true, false}) {
      sample(to_string(b), [&] {
        scaled_copy(y.data(), x.data(), x.size(), b);
        return y.data();
      });
      for (int i = 0; i < 4097; i++)
        CHECK(y[i] == 2 * x[i]);
    }
    // Additional oracle
    {
      F b{1, 2, 3, 4, 5};
      scaled_copy(b.data(), b.data() + 1, 4, true);
      CHECK(b == F({4, 6, 8, 10, 5}));
    }
  });
  return status;
}
