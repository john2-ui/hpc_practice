#pragma once
#include "experiment.hpp"
struct PoolStats {
  U live, peak, failed, largest;
};
#include "../04.03/solution.hpp"
PoolStats allocator_trace(int capacity, const V &ops) {
  valid(capacity > 0 && capacity % 16 == 0);
  Pool pool(capacity);
  map<int, tuple<byte *, int, optional<size_t>>> live;
  map<int, unique_ptr<byte[]>> big;
  PoolStats s{};
  int id = 0;
  for (int op : ops) {
    if (op > 0) {
      int key = id++;
      byte *p;
      optional<size_t> pos;
      if (op > 1024) {
        big[key] = make_unique<byte[]>(op);
        p = big[key].get();
      } else {
        pos = pool.allocate(op);
        if (!pos) {
          s.failed++;
          continue;
        }
        p = pool.data() + *pos;
      }
      memset(p, key % 251, op);
      live[key] = {p, op, pos};
      s.live += op;
      s.peak = max(s.live, s.peak);
    } else {
      int key = -op;
      valid(live.count(key));
      auto [p, n, pos] = live.at(key);
      for (int i = 0; i < n; i++)
        CHECK(p[i] == byte(key % 251));
      if (pos)
        CHECK(pool.release(*pos));
      else
        big.erase(key);
      live.erase(key);
      s.live -= n;
    }
    U end = 0;
    for (auto b : pool.blocks()) {
      CHECK(end == b.offset);
      end += b.size;
    }
    CHECK(end == U(capacity));
  }
  for (auto b : pool.blocks())
    if (b.free)
      s.largest = max(s.largest, U(b.size));
  return s;
}
