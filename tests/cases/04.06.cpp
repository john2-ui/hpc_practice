#include "solution.hpp"
int main() {
  int status = run([] {
    for (int i = 0; i < 20; i++)
      CHECK(construct_batch(20, i) == i);
    CHECK(construct_batch(0, -1) == 0);
    CHECK(construct_batch(20, -1) == 20);
  });
  return status;
}
