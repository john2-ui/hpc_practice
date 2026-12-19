#pragma once
#include "experiment.hpp"

pair<V, int> steal(int n, int p) {
  valid(n >= 0 && p > 0);
  vector<deque<int>> queues(p);
  vector<mutex> locks(p);
  for (int i = 0; i < n; i++)
    queues[0].push_back(i);
  V result(n);
  atomic<int> stolen = 0;
  workers(p, [&](int t) {
    for (;;) {
      int item = -1;
      for (int step = 0; step < p; step++) {
        int k = (t + step) % p;
        lock_guard l(locks[k]);
        auto &q = queues[k];
        if (q.empty())
          continue;
        if (step) {
          item = q.front();
          q.pop_front();
          ++stolen;
        } else {
          item = q.back();
          q.pop_back();
        }
        break;
      }
      if (item < 0)
        return;
      result[item] = item + 1;
    }
  });
  return {result, stolen};
}
