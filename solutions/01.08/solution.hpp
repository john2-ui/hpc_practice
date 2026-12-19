#pragma once
#include "common.hpp"
#include <sys/resource.h>
struct Counters { Tick voluntary,involuntary,minor,major; };
Counters snapshot() {
    rusage r{};
    if(getrusage(RUSAGE_SELF,&r)!=0) throw std::runtime_error("getrusage");
    return {r.ru_nvcsw,r.ru_nivcsw,r.ru_minflt,r.ru_majflt};
}

Counters delta(Counters a, Counters b) {
    Counters d{b.voluntary-a.voluntary,b.involuntary-a.involuntary,
               b.minor-a.minor,b.major-a.major};
    if(std::min({d.voluntary,d.involuntary,d.minor,d.major})<0)
        throw std::invalid_argument("counter decreased");
    return d;
}
