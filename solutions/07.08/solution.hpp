#pragma once
#include "experiment.hpp"

W priorities(bool high) {
  W d(8);
  workers(8, [&](int i) {
    auto q = (high && i % 2) ? QOS_CLASS_USER_INITIATED : QOS_CLASS_UTILITY;
    CHECK(!pthread_set_qos_class_self_np(q, 0));
    auto t = now_ns();
    for (int j = 0; j < (i % 2 ? 10000 : 2000000); j++)
      consume(j);
    d[i] = now_ns() - t;
  });
  return d;
}
