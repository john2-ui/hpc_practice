#pragma once
#include "experiment.hpp"
struct Record {
  U key;
  array<char, 120> payload;
};

U hot_scan(const vector<Record> &rows, bool split) {
  U s = 0;
  if (split) {
    W a;
    for (auto &r : rows)
      a.push_back(r.key);
    for (int j = 0; j < 16; j++) {
      escape_value(a);
      s += accumulate(a.begin(), a.end(), U{});
    }
  } else
    for (int j = 0; j < 16; j++) {
      escape_value(rows);
      for (auto &r : rows)
        s += r.key;
    }
  return s;
}
