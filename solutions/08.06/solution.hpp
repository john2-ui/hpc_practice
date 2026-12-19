#pragma once
#include "experiment.hpp"
struct Row {
  int key;
  int value;
  bool present;
};

map<int, long long> aggregate(const vector<Row> &rows) {
  struct Cell {
    bool full = false;
    int k = 0;
    long long sum = 0;
  };
  vector<Cell> a(8);
  size_t used = 0;
  auto put = [&](int k, long long v) {
    size_t i = unsigned(k) & (a.size() - 1);
    while (a[i].full && a[i].k != k)
      i = (i + 1) & (a.size() - 1);
    if (!a[i].full) {
      a[i] = {true, k, 0};
      used++;
    }
    a[i].sum += v;
  };
  for (auto r : rows)
    if (r.present) {
      if (used * 2 >= a.size()) {
        vector<Cell> old(a.size() * 2);
        old.swap(a);
        used = 0;
        for (auto e : old)
          if (e.full)
            put(e.k, e.sum);
      }
      put(r.key, r.value);
    }
  map<int, long long> result;
  for (auto e : a)
    if (e.full)
      result[e.k] = e.sum;
  return result;
}
