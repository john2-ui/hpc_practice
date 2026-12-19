#include "solution.hpp"
int main() {
  int status = run([] {
    for (bool b : {false, true}) {
      CHECK(qos_probe(b, 31) == 31);
      sample(to_string(b), [&] { return qos_probe(b, 200000); }, 21);
    }
  });
  return status;
}
