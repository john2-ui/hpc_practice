#include "solution.hpp"
int main() {
  int status = run([] {
    vector<Record> a(16384);
    for (int i = 0; i < 16384; i++)
      a[i].key = i % 13;
    CHECK(hot_scan(a, true) == hot_scan(a, false));
    CHECK(hot_scan({Record{7, {}}}, true) == 112);
    for (bool b : {false, true})
      sample(to_string(b), [&] { return hot_scan(a, b); });
  });
  return status;
}
