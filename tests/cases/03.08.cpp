#include "solution.hpp"
int main() {
  int status = run([] {
    for (bool b : {false, true}) {
      W a(65536, 5);
      writes(a, 7, b);
      CHECK(all_of(a.begin(), a.end(), [&](U v) { return v == U(b ? 12 : 7); }));
      sample(to_string(b), [&] {
        writes(a, 5, b);
        return a.data();
      });
    }
  });
  return status;
}
