#include "solution.hpp"
int main() {
  int status = run([] {
    W x(65539);
    iota(x.begin(), x.end(), U(1));
    for (int w : {1, 4, 16, 32}) {
      CHECK(unrolled(x, w) == accumulate(x.begin(), x.end(), U{}));
      CHECK(unrolled({}, w) == 0);
      sample(to_string(w), [&] { return unrolled(x, w); });
    }
  });
  return status;
}
