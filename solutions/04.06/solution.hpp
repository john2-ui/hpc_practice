#pragma once
#include "experiment.hpp"

int construct_batch(int n, int fail) {
  valid(n >= 0);
  int live = 0;
  struct Item {
    int *p;
    Item(int &l, int f) : p(&l) {
      if (l == f)
        throw runtime_error("injected");
      ++l;
    }
    ~Item() { --*p; }
  };
  allocator<Item> a;
  auto p = a.allocate(n);
  int built = 0;
  try {
    for (; built < n; built++)
      construct_at(p + built, live, fail);
  } catch (const runtime_error &) {
  }
  int r = built;
  while (built)
    destroy_at(p + --built);
  a.deallocate(p, n);
  CHECK(live == 0);
  return r;
}
