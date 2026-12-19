#pragma once
#include "experiment.hpp"

W chase(const V &next, W head, int rounds) {
  for (int r = 0; r < rounds; r++)
    for (auto &h : head)
      h = next[h];
  return head;
}
