#pragma once
#include "experiment.hpp"

#include "../08.08/solution.hpp"
long long sampled(const V &x, bool fused) {
  auto log = os_log_create("dev.hpc.practice", "query");
  auto id = os_signpost_id_generate(log);
  os_signpost_interval_begin(log, id, "scan");
  auto r = fused_scan(x, 10, fused);
  os_signpost_interval_end(log, id, "scan");
  return r;
}
