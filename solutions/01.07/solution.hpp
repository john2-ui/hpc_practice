#pragma once
#include "common.hpp"
#include <os/signpost.h>
using Job=std::function<void()>;
void phases(Job prepare, Job compute) {
    static os_log_t log=os_log_create("dev.hpc.practice","stages");
    auto id=os_signpost_id_generate(log);
    os_signpost_interval_begin(log,id,"prepare");
    try { prepare(); }
    catch(...) { os_signpost_interval_end(log,id,"prepare"); throw; }
    os_signpost_interval_end(log,id,"prepare");
    os_signpost_interval_begin(log,id,"compute");
    try { compute(); }
    catch(...) { os_signpost_interval_end(log,id,"compute"); throw; }
    os_signpost_interval_end(log,id,"compute");
}
