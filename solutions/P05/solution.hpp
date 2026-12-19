#include "copy.hpp"
#pragma once
#include "experiment.hpp"

#include "../05.07/solution.hpp"
#include "../05.08/solution.hpp"
#include "../05.09/solution.hpp"
size_t byte_engine(int op, unsigned char *d, const unsigned char *s, size_t n, int value,
                   bool fast) {
  if (op == 0) {
    if (fast && n >= 64)
      copy_asm(d, s, n);
    else if (fast)
      byte_copy(d, s, n);
    else
      for (size_t i = 0; i < n; i++)
        d[i] = s[i];
  } else if (op == 1)
    move_bytes(d, s, n);
  else if (op == 2) {
    size_t i = 0;
    for (; fast && i + 16 <= n; i += 16)
      vst1q_u8(d + i, vdupq_n_u8(value));
    for (; i < n; i++)
      d[i] = value;
  } else if (op == 3) {
    for (size_t i = 0; i < n; i++)
      if (d[i] != s[i])
        return i;
  } else if (fast)
    return find_byte(s, n, value);
  else
    for (size_t i = 0; i < n; i++)
      if (s[i] == (unsigned char)value)
        return i;
  return n;
}
