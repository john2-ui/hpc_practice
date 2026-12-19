#include "solution.hpp"
int main() {
  int status = run([] {
    auto v = shuffled(65537);
    for (int t : {0, 100, 60000, 65537}) {
      auto a = select_rows(v, t, false);
      CHECK(a.size() == size_t(65537 - t));
      CHECK(a == select_rows(v, t, true));
      for (auto i : a)
        CHECK(v[i] >= t);
      sample(to_string(t), [&] { return select_rows(v, t, true); });
    }
    // Additional oracle
    {
      V a(65, 0);
      a[64] = 1;
      CHECK(select_rows(a, 1, true) == V{64});
    }
  });
  return status;
}
