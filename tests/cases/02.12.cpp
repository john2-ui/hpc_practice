#include "solution.hpp"
int main() {
  int status = run([] {
    auto x = shuffled(4096);
    for (auto &v : x)
      v %= 2;
    for (int mode : {0, 1}) {
      if (mode)
        sort(x.begin(), x.end());
      sample(
          "branch-" + to_string(mode),
          [&] {
            U a = 0;
            for (auto v : x)
              asm volatile("cbz %w1,1f\nadd %0,%0,#1\n1:" : "+r"(a) : "r"(v) : "cc");
            return a;
          },
          15);
      for (bool b : {false, true})
        CHECK(events(x, b) == 2048);
    }
  });
  return status;
}
