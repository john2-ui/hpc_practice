#pragma once
#include "experiment.hpp"

#include "../11.04/solution.hpp"
F stream_conv(int fd, const F &h, int block) {
  valid(block > 0 && !h.empty());
  F out, x(block);
  size_t offset = 0;
  while (true) {
    size_t used = 0;
    while (used < x.size() * 4) {
      auto n = read(fd, reinterpret_cast<char *>(x.data()) + used, x.size() * 4 - used);
      if (n < 0 && errno == EINTR)
        continue;
      valid(n >= 0);
      if (!n)
        break;
      used += n;
    }
    valid(used % 4 == 0);
    if (!used)
      break;
    F part(x.begin(), x.begin() + used / 4);
    auto r = spectral(part, h);
    out.resize(offset + r.size());
    for (size_t i = 0; i < r.size(); i++)
      out[offset + i] += r[i];
    offset += part.size();
  }
  return out;
}
