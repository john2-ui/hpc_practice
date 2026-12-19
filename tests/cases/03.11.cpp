#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(resident() > 0);
    cout << resident() << endl;
    {
      auto x = make_unique_for_overwrite<char[]>(1 << 24);
      cout << resident() << endl;
      for (int i = 0; i < (1 << 24); i += 4096)
        x[i] = 1;
      escape_value(x.get());
      cout << resident() << endl;
    }
    cout << resident() << endl;
  });
  return status;
}
