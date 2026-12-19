#include "solution.hpp"
int main() {
  int status = run([] {
    auto p = shuffled(262144);
    V next(p.size());
    for (size_t i = 0; i < p.size(); i++)
      next[p[i]] = p[(i + 1) % p.size()];
    for (int l : {1, 2, 4, 8}) {
      W h;
      for (int j = 0; j < l; j++)
        h.push_back(p[j * 4096]);
      auto z = chase(next, h, 65536 / l);
      for (int j = 0; j < l; j++)
        CHECK(z[j] == U(p[j * 4096 + 65536 / l]));
      sample(to_string(l), [&] { return chase(next, h, 65536 / l); });
    }
  });
  return status;
}
