#pragma once
#include "experiment.hpp"

void stream_op(F &c, const F &a, const F &b, int op) {
  for (size_t i = 0; i < c.size(); i++)
    c[i] = op == 0 ? a[i] : op == 1 ? 2 * a[i] : op == 2 ? a[i] + b[i] : a[i] + 2 * b[i];
}
