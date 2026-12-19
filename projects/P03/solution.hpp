#pragma once
#include "experiment.hpp"
struct Measure {
  int bytes;
  double latency, bandwidth;
};
vector<Measure> profile_memory(int cap);
V knees(const D &y, double ratio) { throw logic_error("TODO P03"); }
