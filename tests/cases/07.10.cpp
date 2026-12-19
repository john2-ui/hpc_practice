#include "solution.hpp"
int main() {
  int status = run([] {
    auto d = thread_usage(5);
    CHECK(d.size() == 2);
    cout << d[0] << " " << d[1] << endl;
  });
  return status;
}
