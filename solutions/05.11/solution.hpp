#pragma once
#include "experiment.hpp"

extern "C" U darwin_step(U);
asm(".text\n.p2align 2\n.globl _darwin_step\n_darwin_step:\nadd x0,x0,#5\nret\n");
U mac_entry(U x) { return darwin_step(x); }
