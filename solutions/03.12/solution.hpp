#pragma once
#include "experiment.hpp"

U huge_hint(bool huge) {
  size_t n = 8 << 20;
  auto p = (unsigned char *)mmap(nullptr, n, PROT_READ | PROT_WRITE,
                                 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  valid(p != MAP_FAILED);
  int status = madvise(p, n, huge ? MADV_HUGEPAGE : MADV_NOHUGEPAGE);
  U s = 0;
  for (size_t i = 0; i < n; i += 4096) {
    p[i] = 1;
    s += p[i];
  }
  escape_value(p);
  ifstream f("/proc/self/smaps");
  string line;
  bool active = false;
  while (getline(f, line)) {
    unsigned long a, b;
    if (sscanf(line.c_str(), "%lx-%lx", &a, &b) == 2)
      active = a <= U(p) && U(p) < b;
    if (active && line.starts_with("AnonHugePages:"))
      cout << status << " " << line << endl;
  }
  munmap(p, n);
  return s;
}
