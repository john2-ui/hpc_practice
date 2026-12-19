#include "solution.hpp"
int main() {
  int status = run([] {
    for (int d : {1, 2, 8, 16, 32}) {
      CHECK(counters(3, d, 71) == 213);
      sample(to_string(d), [&] { return counters(4, d, 100000); });
    }
  });
  return status;
}
