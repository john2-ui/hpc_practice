#include "solution.hpp"
int main() {
  int status = run([] {
    for (int m = 0; m < 3; m++) {
      CHECK(sum_method({1, 2, 3, 4, 5}, m) == 15);
      CHECK(sum_method({}, m) == 0);
      cout << sum_method({1e16, 1, -1e16}, m) << endl;
    }
    CHECK(sum_method({1e16, 1, -1e16}, 2) == 1);
    // Additional oracle
    {
      CHECK(sum_method({-1e18, 1, 1, 1, 1e18}, 2) == 3);
    }
  });
  return status;
}
