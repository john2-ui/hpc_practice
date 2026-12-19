#pragma once
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using Clock = std::chrono::steady_clock;
using Tick = std::int64_t;
using U = std::uint64_t;
inline Tick now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        Clock::now().time_since_epoch()).count();
}
inline void consume(U value) {
    // Compiler barrier only. It does not flush caches or serialize the CPU.
    asm volatile("" : : "r"(value) : "memory");
}
inline void require(bool ok, const char* expr) {
    if (!ok) throw std::runtime_error(expr);
}
#define CHECK(x) require(bool(x), #x)
template<class F> void rejects(F f) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("expected invalid_argument");
}
template<class F> int run(F f) {
    try { f(); std::cout<<"CHECKS OK\n"; return 0; }
    catch(const std::exception& e) { std::cerr<<"FAIL: "<<e.what()<<'\n'; return 1; }
}
