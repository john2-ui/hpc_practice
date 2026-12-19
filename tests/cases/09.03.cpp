#include "solution.hpp"
int main() {
  int status = run([] {
    F a{1, 2, 3, -99, 4, 5, 6, -99};
    CHECK(gemv(a, 2, 3, 4, {1, 2, 3}, false) == F({14, 32}));
    CHECK(gemv(a, 2, 3, 4, {2, 3}, true) == F({14, 19, 24}));
    rejects([&] { gemv(a, 2, 3, 2, {}, false); });
    // Additional oracle
    {
      CHECK(gemv({1, 2, 3, 4, 5, 6}, 3, 2, 2, {2, 1}, false) == F({4, 10, 16}));
    }
  });
  return status;
}
