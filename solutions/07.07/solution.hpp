#pragma once
#include "experiment.hpp"

V waves(int n, const vector<pair<int, int>> &edges) {
  V deg(n), levels(n);
  vector<V> child(n);
  for (auto [a, b] : edges) {
    valid(a >= 0 && b >= 0 && a < n && b < n);
    child[a].push_back(b);
    deg[b]++;
  }
  queue<int> q;
  for (int i = 0; i < n; i++)
    if (!deg[i])
      q.push(i);
  int count = 0;
  while (!q.empty()) {
    int j = q.front();
    q.pop();
    count++;
    for (int k : child[j]) {
      levels[k] = max(levels[k], levels[j] + 1);
      if (!--deg[k])
        q.push(k);
    }
  }
  valid(count == n);
  return levels;
}
