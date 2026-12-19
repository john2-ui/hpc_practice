#pragma once
#include "experiment.hpp"

V dict_codes(const vector<string> &x) {
  unordered_map<string, int> m;
  V ids;
  for (auto &s : x) {
    auto it = m.try_emplace(s, int(m.size())).first;
    ids.push_back(it->second);
  }
  return ids;
}
