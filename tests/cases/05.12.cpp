#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(elf_lookup(5) == 12);
    CHECK(elf_lookup(0) == 7);
  });
  return status;
}
