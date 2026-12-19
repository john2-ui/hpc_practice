#pragma once
#include "experiment.hpp"

// Preserve input row ids in each partition. The sink can process bounded batches.
template <class Emit>
void join_parts(const V &a, const V &b, int limit, int buckets, Emit emit) {
  valid(limit > 0 && buckets > 0);
  vector<V> left(buckets), right(buckets);
  for (int i = 0; i < int(a.size()); i++)
    left[unsigned(a[i]) % buckets].push_back(i);
  for (int j = 0; j < int(b.size()); j++)
    right[unsigned(b[j]) % buckets].push_back(j);
  vector<pair<int, int>> buf;
  for (int p = 0; p < buckets; p++) {
    unordered_map<int, V> index;
    for (auto j : right[p])
      index[b[j]].push_back(j);
    for (auto i : left[p]) {
      auto it = index.find(a[i]);
      if (it == index.end())
        continue;
      for (int j : it->second) {
        buf.emplace_back(i, j);
        if (int(buf.size()) == limit) {
          emit(buf);
          buf.clear();
        }
      }
    }
  }
  if (!buf.empty())
    emit(buf);
}
vector<pair<int, int>> join_ids(const V &a, const V &b, int limit) {
  vector<pair<int, int>> y;
  join_parts(a, b, limit, 8,
             [&](auto &chunk) { y.insert(y.end(), chunk.begin(), chunk.end()); });
  sort(y.begin(), y.end());
  return y;
}
