#include "solution.hpp"
int main() {
  int status = run([] {
    vector<pair<int, int>> e{{0, 1}, {0, 2}, {1, 3}, {2, 3}};
    for (int p : {1, 2, 4}) {
      CHECK(execute_graph({1, 2, 3, 4}, e, p, -1) == D({1, 3, 4, 11}));
      rejects([&] { execute_graph({1, 2, 3, 4}, e, p, 2); });
      rejects([&] { execute_graph({1}, {{0, 0}}, p, -1); });
    }
    D a(200, 1);
    sample("wide", [&] { return execute_graph(a, {}, 4, -1); });
    // Additional oracle
    {
      D x(97, 1);
      vector<pair<int, int>> edges;
      for (int i = 1; i < 97; i++)
        edges.emplace_back(i - 1, i);
      auto u = execute_graph(x, edges, 4, -1);
      CHECK(u.back() == 97);
      CHECK(execute_graph({}, {}, 3, -1).empty());
    }
  });
  return status;
}
