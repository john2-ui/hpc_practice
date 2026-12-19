#pragma once
#include "common.hpp"

U checksum(const std::vector<U>& input) {
    U acc=1;
    for (auto x:input) acc=acc*33+x;
    return acc;
}

void measured(const std::vector<U>& input) {
    consume(checksum(input));
}
