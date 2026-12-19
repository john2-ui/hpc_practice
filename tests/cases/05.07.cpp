#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n = 0; n < 130; n++)
      for (int j = 0; j < 17; j++) {
        vector<unsigned char> s(170), d(170, 91), g = d;
        iota(s.begin(), s.end(), 0);
        copy_n(s.begin() + 3, n, g.begin() + j);
        byte_copy(d.data() + j, s.data() + 3, n);
        CHECK(d == g);
      }
  });
  return status;
}
