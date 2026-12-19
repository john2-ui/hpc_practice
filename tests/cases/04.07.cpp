#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(lifetime({7, 4, 0, 5, -1}) == W({5, 11, 16}));
    rejects([] { lifetime({1, 0, 0}); });
    V v;
    for (int i = 0; i < 5000; i++)
      v.insert(v.end(), {i % 64 + 1, -i});
    sample("replay", [&] { return lifetime(v); });
    // Additional oracle
    {
      CHECK(lifetime({3, 4, -1, 7, 0, -2}) == W({0, 10, 14}));
    }
  });
  return status;
}
