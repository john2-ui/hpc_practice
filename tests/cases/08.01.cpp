#include "solution.hpp"
int main() {
  int status = run([] {
    vector<Row> v{{1, 3, true}, {2, 7, false}, {3, 4, true}};
    CHECK(layout(v, 2) == V({1, 2, 3, 7, 1, 0, 3, 4, 1}));
    CHECK(layout(v, 1) == V({1, 3, 1, 2, 7, 0, 3, 4, 1}));
    CHECK(layout(v, 3) == V({1, 2, 3, 3, 7, 4, 1, 0, 1}));
  });
  return status;
}
