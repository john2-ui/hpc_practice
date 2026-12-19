#pragma once
#include "experiment.hpp"

V placement(int p) {
  cpu_set_t allowed;
  CPU_ZERO(&allowed);
  valid(sched_getaffinity(0, sizeof allowed, &allowed) == 0);
  V ids, r(p);
  for (int j = 0; j < CPU_SETSIZE; j++)
    if (CPU_ISSET(j, &allowed))
      ids.push_back(j);
  workers(p, [&](int i) {
    cpu_set_t s;
    CPU_ZERO(&s);
    CPU_SET(ids[i % ids.size()], &s);
    int e = pthread_setaffinity_np(pthread_self(), sizeof s, &s);
    r[i] = e ? -1 : sched_getcpu();
  });
  return r;
}
