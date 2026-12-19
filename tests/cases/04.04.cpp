#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(size_bins({1, 16, 17, 1025, 4096, 4097}) == V({16, 16, 32, 2048, 4096, 4097}));
    rejects([] { size_bins({0}); });
    auto x = seq(10000);
    x.erase(x.begin());
    sample("bins", [&] { return size_bins(x); });
  });
  return status;
}
