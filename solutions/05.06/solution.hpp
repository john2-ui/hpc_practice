#pragma once
#include "experiment.hpp"

extern "C" U bridge(U (*fn)(U), U x);
#ifdef __APPLE__
#define BRIDGE_LABEL "_bridge"
#else
#define BRIDGE_LABEL "bridge"
#endif
asm(".text\n.p2align 2\n.globl " BRIDGE_LABEL "\n" BRIDGE_LABEL ":\n"
    "stp x29,x30,[sp,#-16]!\nmov x29,sp\nmov x9,x0\nmov x0,x1\nblr x9\nadd x0,x0,#1\nldp "
    "x29,x30,[sp],#16\nret\n");
U nested(U (*fn)(U), U x) { return bridge(fn, x); }
