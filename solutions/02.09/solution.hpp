#pragma once
#include "experiment.hpp"

U dispatch(V keys, bool grouped) {
  using Fn = U (*)(U);
  Fn f[2] = {+[](U x) { return 2 * x + 1; }, +[](U x) { return 3 * x + 2; }};
  if (grouped)
    partition(keys.begin(), keys.end(), [](int x) { return !(x & 1); });
  U s = 0;
  for (int x : keys)
    s += f[x & 1](x);
  return s;
}
