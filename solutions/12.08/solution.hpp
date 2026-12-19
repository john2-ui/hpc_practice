#pragma once
#include "experiment.hpp"

int tune(const V &candidates, int budget, const function<double(int)> &time) {
  valid(budget > 0 && !candidates.empty());
  double best = INFINITY;
  int winner = -1;
  set<int> seen;
  for (int c : candidates) {
    if (!seen.insert(c).second)
      continue;
    double t = slowest(time(c));
    if (t < best) {
      best = t;
      winner = c;
    }
    if (!--budget)
      break;
  }
  return winner;
}
