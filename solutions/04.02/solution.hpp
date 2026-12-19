#pragma once
#include "experiment.hpp"

V arena(int cap, const V &ops) {
  valid(cap >= 0);
  V out, marks;
  int p = 0;
  for (int n : ops) {
    if (n > 0) {
      if (n > cap - p)
        out.push_back(-1);
      else {
        out.push_back(p);
        p += n;
      }
    } else if (!n)
      marks.push_back(p);
    else {
      valid(!marks.empty());
      p = marks.back();
      marks.pop_back();
    }
  }
  return out;
}
