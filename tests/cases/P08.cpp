#include "solution.hpp"
int main() {
  int status = run([] {
    vector<Row> a{{2, 3, true}, {2, 7, false}, {2, -1, true}, {3, 4, true}, {1, 2, true}};
    V keys{3, 2, 2};
    for (int n : {1, 2, 11})
      for (int t : {-1, 2, 8}) {
        map<int, long long> g;
        for (auto r : a)
          for (int k : keys)
            if (r.present && r.value >= t && k == r.key)
              g[k] += r.value;
        auto v = query(a, keys, t, n);
        CHECK((v == vector<pair<int, long long>>(g.begin(), g.end())));
      }
    rejects([&] { query(a, keys, 0, 0); });
    // Additional oracle
    {
      mt19937 r(8);
      vector<Row> v;
      V right;
      for (int i = 0; i < 311; i++) {
        v.push_back({int(r() % 37) - 18, int(r() % 101) - 50, bool(i % 4)});
        right.push_back(i % 17);
      }
      for (int b : {1, 18, 500}) {
        map<int, long long> g;
        for (auto row : v)
          if (row.present && row.value >= -9)
            for (int key : right)
              if (key == row.key)
                g[key] += row.value;
        auto f = [&] { return query(v, right, -9, b); };
        CHECK((f() == vector<pair<int, long long>>(g.begin(), g.end())));
        sample(to_string(b), f);
      }
    }
  });
  return status;
}
