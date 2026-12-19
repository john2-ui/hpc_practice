#pragma once
#include "experiment.hpp"
struct Row {
  int key;
  int value;
  bool present;
};
map<int, long long> aggregate(const vector<Row> &rows) { throw logic_error("TODO 08.06"); }
