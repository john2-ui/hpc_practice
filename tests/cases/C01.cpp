#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {17, 64, 113})
      for (int v : {0, 1, 2}) {
        auto e = research(n, v, 7);
        CHECK(e.ns.size() == 7 && isfinite(e.max_error) && isfinite(e.tolerance) &&
              e.tolerance >= 0 && e.max_error >= 0 && e.max_error <= e.tolerance);
        cout << n << "," << v << "," << e.max_error;
        for (auto t : e.ns) {
          CHECK(t > 0);
          cout << "," << t;
        }
        cout << endl;
      }
  });
  return status;
}
