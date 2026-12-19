#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {0, 3, 8, 17, 65539}) {
      auto a = signal(n);
      CHECK(near(horizontal(a), accumulate(a.begin(), a.end(), 0.)));
      sample(to_string(n), [&] { return horizontal(a); });
    }
  });
  return status;
}
