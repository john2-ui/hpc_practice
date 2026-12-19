#pragma once
#include "experiment.hpp"
struct Row {
  int key;
  int value;
  bool present;
};

V layout(const vector<Row> &rows, int block) {
  valid(block > 0);
  V v;
  for (int i = 0; i < int(rows.size()); i += block)
    for (int f = 0; f < 3; f++)
      for (int j = i; j < min(i + block, int(rows.size())); j++) {
        auto r = rows[j];
        v.push_back(f == 0 ? r.key : f == 1 ? r.value : r.present);
      }
  return v;
}
