#pragma once
#include "common.hpp"
#include <cstddef>
#include <optional>
struct Block { std::size_t offset, size; bool free; };
