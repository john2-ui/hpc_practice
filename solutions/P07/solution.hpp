#pragma once
#include "runtime.hpp"
#include "../07.07/solution.hpp"
D execute_graph(const D &x, const vector<pair<int, int>> &edges, int p, int fail) {
  valid(p > 0);
  int n = x.size();
  auto layers = waves(n, edges);
  vector<V> parents(n), bins(n);
  for (auto [a, b] : edges)
    parents[b].push_back(a);
  for (int i = 0; i < n; i++)
    bins[layers[i]].push_back(i);
  Runtime rt(p);
  D y = x;
  for (auto &jobs : bins)
    if (!jobs.empty())
      rt.batch(jobs, [&](int i) {
        if (i == fail)
          throw invalid_argument("injected job failure");
        for (int parent : parents[i])
          y[i] += y[parent];
      });
  if (getenv("HPC_TRACE"))
    rt.dump(cout);
  return y;
}
