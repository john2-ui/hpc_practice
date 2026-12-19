#pragma once
#include "experiment.hpp"

U discard_page(bool advise) {
  size_t p = sysconf(_SC_PAGESIZE);
  auto a = (unsigned char *)mmap(nullptr, 3 * p, PROT_READ | PROT_WRITE,
                                 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  valid(a != MAP_FAILED);
  memset(a, 7, 3 * p);
  if (advise)
    CHECK(madvise(a + p, p, MADV_DONTNEED) == 0);
  U r = a[0] + a[2 * p] + a[p];
  munmap(a, 3 * p);
  return r;
}
