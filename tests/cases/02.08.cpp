#include "solution.hpp"
int main() {
  int status = run([] {
    for (int b : {1, 16, 256}) {
      CHECK(footprint(b, 10) == 2561);
      sample(to_string(b), [&] { return footprint(b, 256); });
    }
  });
  return status;
}
