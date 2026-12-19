#pragma once
#include "experiment.hpp"

V radix_sort(V x) {
  V tmp(x.size());
  for (int bit = 0; bit < 32; bit += 8) {
    int a[256]{};
    auto key = [&](int v) { return ((unsigned(v) ^ 0x80000000u) >> bit) & 255; };
    for (int v : x)
      a[key(v)]++;
    exclusive_scan(a, a + 256, a, 0);
    for (int v : x)
      tmp[a[key(v)]++] = v;
    x.swap(tmp);
  }
  return x;
}
