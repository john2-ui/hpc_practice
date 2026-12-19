#include "solution.hpp"
int main() {
  int status = run([] {
    for (bool b : {false, true}) {
      auto d = touch_buffer(b);
      CHECK(d.size() == 2);
      cout << d[0] << " " << d[1] << endl;
    }
  });
  return status;
}
