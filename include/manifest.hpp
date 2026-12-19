#pragma once
#include "common.hpp"
struct Manifest {
    std::string compiler, flags;
    U seed, fingerprint;
    std::vector<Tick> samples;
    bool operator==(const Manifest&) const = default;
};
