#pragma once
#include "experiment.hpp"

W tracked(int n) {
  valid(n >= 0);
  vector<unique_ptr<char[]>> a;
  W r;
  auto log = os_log_create("dev.hpc.practice", "alloc");
  auto id = os_signpost_id_generate(log);
  os_signpost_interval_begin(log, id, "allocate");
  for (int i = 0; i < n; i++)
    a.push_back(make_unique<char[]>(1024));
  r.push_back(a.size());
  os_signpost_interval_end(log, id, "allocate");
  a.resize(n / 2);
  r.push_back(a.size());
  escape_value(a);
  a.clear();
  r.push_back(a.size());
  return r;
}
