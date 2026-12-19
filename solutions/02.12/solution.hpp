#pragma once
#include "experiment.hpp"

U events(const V &v, bool misses) {
  perf_event_attr e{};
  e.size = sizeof(e);
  e.type = PERF_TYPE_HARDWARE;
  e.config = misses ? PERF_COUNT_HW_BRANCH_MISSES : PERF_COUNT_HW_BRANCH_INSTRUCTIONS;
  e.disabled = 1;
  e.exclude_kernel = 1;
  e.exclude_hv = 1;
  int fd = syscall(SYS_perf_event_open, &e, 0, -1, -1, 0);
  U sum = 0, count = 0;
  if (fd >= 0)
    if (ioctl(fd, PERF_EVENT_IOC_ENABLE, 0) < 0) {
      close(fd);
      fd = -1;
    }
  for (int i : v)
    asm volatile("cbz %w1,1f\n add %0,%0,#1\n1:" : "+r"(sum) : "r"(i));
  if (fd >= 0) {
    if (ioctl(fd, PERF_EVENT_IOC_DISABLE, 0) == 0 && read(fd, &count, 8) == 8)
      cout << "event " << count << endl;
    else
      cout << "unavailable\n";
    close(fd);
  } else
    cout << "unavailable\n";
  return sum;
}
