#pragma once
#include "common.hpp"

template<class Time, class Task>
double per_call(std::size_t count, Time clock, Task work) {
    if (!count) throw std::invalid_argument("empty batch");
    auto start = clock();
    for (std::size_t i=0; i<count; ++i) work();
    auto stop = clock();
    if (stop < start) throw std::invalid_argument("clock went backwards");
    return double(stop-start)/count;
}
