#pragma once
#include "experiment.hpp"

U qos_probe(bool high, int n) {
  U v = 0;
  thread t([&] {
    CHECK(pthread_set_qos_class_self_np(high ? QOS_CLASS_USER_INITIATED : QOS_CLASS_UTILITY,
                                        0) == 0);
    for (int i = 0; i < n; i++)
      asm("add %0,%0,#1" : "+r"(v));
  });
  t.join();
  return v;
}
