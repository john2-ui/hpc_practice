#include "solution.hpp"
int main() {
  int status = run([] {
    auto a = placement(4);
    CHECK(a.size() == 4);
    for (int x : a)
      cout << x << " ";
    cout << endl;
  });
  return status;
}
