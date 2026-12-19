#pragma once
#include "experiment.hpp"

pair<V, int> reuse_slots(const vector<V> &parents) {
  int n = parents.size();
  V last = seq(n), out;
  for (int i = 0; i < n; i++)
    for (int p : parents[i]) {
      valid(p >= 0 && p < i);
      last[p] = i;
    }
  V free;
  int total = 0;
  vector<V> release(n + 1);
  for (int i = 0; i < n; i++) {
    for (int slot : release[i])
      free.push_back(slot);
    int slot;
    if (free.empty())
      slot = total++;
    else {
      slot = free.back();
      free.pop_back();
    }
    out.push_back(slot);
    release[last[i] + 1].push_back(slot);
  }
  return {out, total};
}

// Reindex a general acyclic graph, then map the physical slots back to original ids.
pair<V, int> plan_unordered(const vector<V> &parents) {
  int n = parents.size();
  vector<V> children(n);
  V degree(n), order, renumber(n);
  queue<int> q;
  for (int i = 0; i < n; i++) {
    for (int j : parents[i]) {
      valid(j >= 0 && j < n);
      children[j].push_back(i);
    }
    degree[i] = parents[i].size();
    if (!degree[i])
      q.push(i);
  }
  while (!q.empty()) {
    int v = q.front();
    q.pop();
    renumber[v] = order.size();
    order.push_back(v);
    for (int c : children[v])
      if (--degree[c] == 0)
        q.push(c);
  }
  valid(int(order.size()) == n);
  vector<V> sorted(n);
  for (int i = 0; i < n; i++)
    for (int j : parents[i])
      sorted[renumber[i]].push_back(renumber[j]);
  auto [v, count] = reuse_slots(sorted);
  V slots(n);
  for (int i = 0; i < n; i++)
    slots[order[i]] = v[i];
  return {slots, count};
}
