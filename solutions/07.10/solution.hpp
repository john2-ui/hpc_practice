#pragma once
#include "experiment.hpp"

W thread_usage(int loops) {
  rusage a{}, b{};
  valid(!getrusage(RUSAGE_THREAD, &a));
  for (int i = 0; i < loops; i++)
    this_thread::sleep_for(chrono::milliseconds(1));
  valid(!getrusage(RUSAGE_THREAD, &b));
  return {U(b.ru_nvcsw - a.ru_nvcsw), U(b.ru_nivcsw - a.ru_nivcsw)};
}
