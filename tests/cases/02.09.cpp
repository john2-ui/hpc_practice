#include "solution.hpp"
int main() {
  int status = run([] {
    auto v = shuffled(20000);
    U g = 0;
    for (int x : v)
      g += x % 2 ? 3 * x + 2 : 2 * x + 1;
    for (bool b : {false, true}) {
      CHECK(dispatch(v, b) == g);
      sample(to_string(b), [&] { return dispatch(v, b); });
    }
  });
  return status;
}
