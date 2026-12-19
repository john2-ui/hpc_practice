#pragma once
#include "experiment.hpp"

W lifetime(const V &ops) {
  U live = 0, peak = 0, retained = 0;
  W sizes;
  for (int op : ops) {
    if (op > 0) {
      sizes.push_back(op);
      live += op;
      retained += op;
      peak = max(live, peak);
    } else {
      auto i = size_t(-int64_t(op));
      valid(i < sizes.size() && sizes[i]);
      live -= exchange(sizes[i], 0);
    }
  }
  return {live, peak, retained};
}
