#include "solution.hpp"
int main() {
  int status = run([] {
    auto y =
        attention({{100}, {0}, {0}}, {{100}, {-100}}, {{2}, {8}}, {{1, 1}, {1, 1}, {0, 0}});
    CHECK(y == Mat({{2}, {5}, {0}}));
    // Additional oracle
    {
      auto v = attention({{1, 1}}, {{0, 0}, {1, 1}}, {{0}, {1}}, {{1, 1}});
      CHECK(near(v[0][0], 1 / (1 + exp(-sqrt(2.)))));
    }
  });
  return status;
}
