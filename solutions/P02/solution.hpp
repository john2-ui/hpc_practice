#pragma once
#include "experiment.hpp"
struct Probe {
  string name;
  U check;
  vector<Tick> ns;
};
#include "../02.02/solution.hpp"
#include "../02.05/solution.hpp"
#include "../02.07/solution.hpp"
vector<Probe> explore(int n, U seed) {
  valid(n >= 256 && n % 8 == 0);
  mt19937 rng(seed);
  V flags(n), ring(n), order = seq(n);
  shuffle(order.begin(), order.end(), rng);
  for (int i = 0; i < n; i++) {
    flags[i] = i < n / 2;
    ring[order[i]] = order[(i + 1) % n];
  }
  vector<Probe> out;
  auto record = [&](string tag, auto f) {
    Probe v{tag, f(), {}};
    for (int j = 0; j < 9; j++) {
      auto t = now_ns();
      auto r = f();
      consume(r);
      v.ns.push_back(now_ns() - t);
      CHECK(v.check == r);
    }
    out.push_back(v);
  };
  for (int q : {1, 4, 8}) {
    record("chain" + to_string(q), [&] { return streams(n, q); });
  }
  record("runs", [&] { return branch_count(flags); });
  shuffle(flags.begin(), flags.end(), rng);
  record("random", [&] { return branch_count(flags); });
  for (int l : {1, 4}) {
    W h;
    for (int j = 0; j < l; j++)
      h.push_back(order[j * n / l]);
    record("ring" + to_string(l), [&] {
      auto v = chase(ring, h, n / l);
      return accumulate(v.begin(), v.end(), U{});
    });
  }
  return out;
}
