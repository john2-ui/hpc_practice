#include "solution.hpp"
int main() {
  int status = run([] {
    Mat x{{1, 2, 3}, {3, 2, 1}}, h{{1, 2}, {3, 1}};
    CHECK(channels(x, h, 0) == F({13, 12}));
    CHECK(channels(x, h, 1) == F({10, 13, 12, 7}));
    // Additional oracle
    {
      CHECK(channels({{1, 2, 3}}, {{1, 2}}, 0) == F({4, 7}));
    }
  });
  return status;
}
