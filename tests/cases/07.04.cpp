#include "solution.hpp"
int main() {
  int status = run([] {
    for (int i = 0; i < 10; i++) {
      CHECK(queued(3, {1, 2, -3}, -1) == V({1, 4, 9}));
      CHECK(queued(2, {}, -1).empty());
      rejects([] { queued(2, {1, 2}, 1); });
    }
  });
  return status;
}
