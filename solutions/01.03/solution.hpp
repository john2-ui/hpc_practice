#pragma once
#include "common.hpp"
struct Trace { Tick alloc,init; std::vector<Tick> scans; U sum; };
Trace profile(std::size_t n, int rounds) {
    if (!n || rounds<1) throw std::invalid_argument("size");
    Trace out{};
    out.scans.reserve(rounds);
    auto t=now_ns();
    auto a=std::make_unique_for_overwrite<U[]>(n);
    auto u=now_ns();
    std::iota(a.get(),a.get()+n,U{1});
    consume(reinterpret_cast<std::uintptr_t>(a.get()));
    auto v=now_ns();
    out.alloc=u-t; out.init=v-u;
    for(int i=0;i<rounds;++i) {
        auto start=now_ns();
        out.sum=std::accumulate(a.get(),a.get()+n,U{0});
        consume(out.sum);
        out.scans.push_back(now_ns()-start);
    }
    return out;
}
