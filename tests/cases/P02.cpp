#include "solution.hpp"
int main() {
  int status = run([] {
    rejects([] { explore(3, 1); });
    for (int n : {4096, 65536, 98304}) {
      auto p = explore(n, 42), q = explore(n, 42);
      CHECK(p.size() == 7 && q.size() == 7);
      for (size_t i = 0; i < p.size(); i++) {
        auto &v = p[i];
        CHECK(v.check == q[i].check && v.ns.size() >= 7);
        if (i < 3)
          CHECK(v.check == 3 * U(n));
        if (i == 3 || i == 4)
          CHECK(v.check == U(n / 2));
        cout << v.name << "," << n << "," << v.check;
        for (auto d : v.ns)
          cout << "," << d;
        cout << endl;
      }
    }
  });
  return status;
}
