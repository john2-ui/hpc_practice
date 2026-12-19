#pragma once
#include "experiment.hpp"

optional<U> aligned_slice(U pos, U size, U align, U cap) {
  if (!has_single_bit(align) || pos > cap)
    return {};
  U pad = (-pos) & (align - 1);
  if (pad > cap - pos || size > cap - pos - pad)
    return {};
  return pos + pad;
}
