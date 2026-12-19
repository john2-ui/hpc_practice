#pragma once
#include "experiment.hpp"
struct PoolStats {
  U live, peak, failed, largest;
};
PoolStats allocator_trace(int capacity, const V &ops) { throw logic_error("TODO P04"); }
