#pragma once
#include "experiment.hpp"

extern "C" U elf_step(U);
asm(".text\n.p2align 2\n.global elf_step\n.type elf_step,%function\nelf_step:\nadd "
    "x0,x0,#7\nret\n");
U elf_lookup(U x) {
  void *h = dlopen(nullptr, RTLD_NOW);
  valid(h);
  auto f = reinterpret_cast<U (*)(U)>(dlsym(h, "elf_step"));
  valid(f);
  U r = f(x);
  dlclose(h);
  return r;
}
