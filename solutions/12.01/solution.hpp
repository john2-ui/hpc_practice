#pragma once
#include "experiment.hpp"

pair<int, int> shard(int n) {
  valid(n >= 0);
  int p = ranks(), r = rank_id();
  return {n * r / p, n * (r + 1) / p};
}
