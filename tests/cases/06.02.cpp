#include "solution.hpp"
int main() {
  int status = run([] {
    V a{-2147483647, -262145, -5, -4, 0, 3, 4, 7, 2147483647};
    auto y = narrow(a);
    for (size_t i = 0; i < a.size(); i++)
      CHECK(y[i] == clamp(floor((a[i] + 4.) / 8), -32768., 32767.));
  });
  return status;
}
