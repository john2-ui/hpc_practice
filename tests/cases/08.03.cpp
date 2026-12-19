#include "solution.hpp"
int main() {
  int status = run([] {
    CHECK(dict_codes({"b", "", "b", "a", ""}) == V({0, 1, 0, 2, 1}));
    vector<string> x;
    for (int i = 0; i < 10000; i++)
      x.push_back(to_string(i % 81));
    sample("encode", [&] { return dict_codes(x); });
  });
  return status;
}
