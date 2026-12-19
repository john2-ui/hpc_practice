#pragma once
#include "experiment.hpp"
struct Record {
  U key;
  array<char, 120> payload;
};
U hot_scan(const vector<Record> &rows, bool split) { throw logic_error("TODO 04.08"); }
