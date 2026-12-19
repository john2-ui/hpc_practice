#pragma once
#include "experiment.hpp"

V page_order(int pages, int bytes, bool scatter) {
  valid(pages > 0 && bytes > 0);
  auto a = shuffled(pages);
  for (auto &i : a)
    i = i * bytes + (scatter ? (i * 61) % bytes : 0);
  return a;
}
