#include "solution.hpp"
int main() {
  int status = run([] {
    auto r = topology();
    CHECK(r.at("hw.cachelinesize") > 0);
    for (auto [k, v] : r)
      cout << k << " " << v << endl;
  });
  return status;
}
