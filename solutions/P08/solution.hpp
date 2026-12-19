#pragma once
#include "experiment.hpp"
struct Row {
  int key, value;
  bool present;
};
#include "query.hpp"
vector<pair<int, long long>> query(const vector<Row> &rows, const V &keys, int threshold,
                                   int batch) {
  valid(batch > 0);
  ColumnBatch input;
  JoinAggregate executor(keys);
  for (size_t i = 0; i < rows.size(); i += batch) {
    input.load(rows, i, batch);
    executor.take(input, input.select(threshold));
  }
  vector<pair<int, long long>> result;
  executor.finish(batch, [&](const auto &chunk) {
    result.insert(result.end(), chunk.begin(), chunk.end());
  });
  return result;
}
