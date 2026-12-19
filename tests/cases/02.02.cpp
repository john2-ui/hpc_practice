#include "solution.hpp"
int main() {
  int status = run([] {
    for (int p : {1, 2, 4, 8}) {
      CHECK(streams(32768, p) == 98304);
      sample(to_string(p), [&] { return streams(32768, p); });
    }
    rejects([] { streams(3, 2); });
  });
  return status;
}
