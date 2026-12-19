#include "solution.hpp"
int main() {
  int status = run([] {
    for (bool b : {false, true}) {
      auto d = priorities(b);
      CHECK(d.size() == 8);
      for (auto x : d)
        cout << x << " ";
      cout << endl;
    }
  });
  return status;
}
