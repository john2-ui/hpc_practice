#pragma once
#include "experiment.hpp"
struct Row {
  int key;
  int value;
  bool present;
};
vector<pair<int, long long>> query(const vector<Row> &rows, const V &keys, int threshold,
                                   int batch) {
  throw logic_error("TODO P08");
}
