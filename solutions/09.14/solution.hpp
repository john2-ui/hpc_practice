#pragma once
#include "experiment.hpp"

W touch_buffer(bool warm) {
  size_t n = 8 << 20;
  auto p = (unsigned char *)mmap(nullptr, n, PROT_READ | PROT_WRITE,
                                 MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
  valid(p != MAP_FAILED);
  if (warm)
    for (size_t j = 0; j < n; j += sysconf(_SC_PAGESIZE))
      p[j] = 0;
  escape_value(p);
  W d;
  for (int i = 0; i < 2; i++) {
    rusage a{}, b{};
    getrusage(RUSAGE_SELF, &a);
    memset(p, 4, n);
    escape_value(p);
    getrusage(RUSAGE_SELF, &b);
    d.push_back(b.ru_minflt - a.ru_minflt);
  }
  munmap(p, n);
  return d;
}
