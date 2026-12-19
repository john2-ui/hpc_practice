#include "solution.hpp"
int main() {
  int status = run([] {
    for (int b : {1, 4, 16, 64}) {
      auto x = signal(257 * 129);
      auto y = transpose_tile(x, 257, 129, b);
      CHECK(y[257] == x[1]);
      CHECK(transpose_tile(y, 129, 257, b) == x);
      sample(to_string(b), [&] { return transpose_tile(x, 257, 129, b); });
    }
    rejects([] { transpose_tile({}, 0, 0, 0); });
  });
  return status;
}
