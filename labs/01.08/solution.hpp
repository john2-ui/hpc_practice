#pragma once
#include "common.hpp"
#include <sys/resource.h>
struct Counters { Tick voluntary,involuntary,minor,major; };
Counters snapshot() {
    // TODO 01.08
    throw std::logic_error("TODO 01.08");
}

Counters delta(Counters a, Counters b) {
    // TODO 01.08
    throw std::logic_error("TODO 01.08");
}
