#include "solution.hpp"
int main() {
  int status = run([] {
    int p = sysconf(_SC_PAGESIZE);
    for (int n : {8, 128, 2048})
      for (bool b : {false, true}) {
        vector<unsigned char> x(n * p, 1);
        auto v = page_order(n, p, b);
        set<int> s;
        for (int j : v) {
          CHECK(j >= 0 && j < n * p);
          s.insert(j / p);
        }
        CHECK(int(s.size()) == n);
        sample(to_string(n) + to_string(b), [&] {
          U z = 0;
          for (int j : v)
            z += x[j];
          return z;
        });
      }
    // Additional oracle
    {
      auto p = page_order(11, 4096, true);
      for (auto i : p)
        CHECK(i % 4096 == ((i / 4096) * 61) % 4096);
    }
  });
  return status;
}
