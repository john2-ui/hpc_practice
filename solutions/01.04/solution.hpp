#pragma once
#include "common.hpp"

std::vector<std::string> schedule(int pairs, U seed) {
    if(pairs<1) throw std::invalid_argument("pairs");
    std::mt19937_64 gen(seed);
    std::vector<std::string> v;
    for(int i=0;i<pairs;++i) v.push_back(i%2?"BA":"AB");
    for(std::size_t i=v.size();i>1;--i) {
        U bound=U(i), r;
        do { r=gen(); } while (r < (U(0)-bound)%bound);
        std::swap(v[i-1],v[r%bound]);
    }
    return v;
}
