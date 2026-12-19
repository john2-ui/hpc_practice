#pragma once
#include "experiment.hpp"
struct ColumnBatch {
  V keys, values;
  vector<unsigned char> valid_bits;
  void load(const vector<Row> &rows, size_t start, size_t length) {
    keys.clear();
    values.clear();
    valid_bits.clear();
    for (size_t i = start; i < min(start + length, rows.size()); i++) {
      keys.push_back(rows[i].key);
      values.push_back(rows[i].value);
      valid_bits.push_back(rows[i].present);
    }
  }
  V select(int threshold) const {
    V ids;
    for (int i = 0; i < int(keys.size()); i++)
      if (valid_bits[i] && values[i] >= threshold)
        ids.push_back(i);
    return ids;
  }
};
struct JoinAggregate {
  unordered_map<int, long long> freq, groups;
  explicit JoinAggregate(const V &keys) {
    for (int k : keys)
      ++freq[k];
  }
  void take(const ColumnBatch &batch, const V &ids) {
    for (int i : ids) {
      int k = batch.keys[i];
      auto it = freq.find(k);
      if (it != freq.end())
        groups[k] += it->second * batch.values[i];
    }
  }
  template <class Emit> void finish(int limit, Emit emit) const {
    V keys;
    for (const auto &[k, v] : groups)
      keys.push_back(k);
    sort(keys.begin(), keys.end());
    vector<pair<int, long long>> output;
    for (int k : keys) {
      output.emplace_back(k, groups.at(k));
      if (int(output.size()) == limit) {
        emit(output);
        output.clear();
      }
    }
    if (!output.empty())
      emit(output);
  }
};
