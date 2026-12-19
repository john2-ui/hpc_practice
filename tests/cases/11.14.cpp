#include "solution.hpp"
int main() {
  int status = run([] {
    auto v = infer_usage(20);
    CHECK(v.size() == 3 && v.back() > 0);
    for (auto x : v)
      cout << x << endl;
  });
  return status;
}
