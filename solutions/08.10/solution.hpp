#pragma once
#include "experiment.hpp"

U file_sum(int fd, size_t n, bool mapped) {
  if (!n)
    return 0;
  U s = 0;
  if (mapped) {
    auto p = (unsigned char *)mmap(nullptr, n, PROT_READ, MAP_PRIVATE, fd, 0);
    valid(p != MAP_FAILED);
    s = accumulate(p, p + n, U{});
    munmap(p, n);
  } else {
    unsigned char b[4096];
    size_t i = 0;
    while (i < n) {
      auto k = pread(fd, b, min(n - i, sizeof b), i);
      valid(k > 0);
      s = accumulate(b, b + k, s);
      i += k;
    }
  }
  return s;
}
