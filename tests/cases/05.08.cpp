#include "solution.hpp"
int main() {
  int status = run([] {
    for (int i = 0; i < 32; i++)
      for (int j = 0; j < 32; j++)
        for (int n : {0, 1, 7, 31}) {
          array<unsigned char, 64> a;
          iota(a.begin(), a.end(), 1);
          auto b = a;
          memmove(b.data() + i, b.data() + j, n);
          move_bytes(a.data() + i, a.data() + j, n);
          CHECK(a == b);
        }
  });
  return status;
}
