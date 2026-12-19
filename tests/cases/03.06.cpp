#include "solution.hpp"
int main() {
  int status = run([] {
    W a(262144);
    iota(a.begin(), a.end(), 1);
    for (auto v : {seq(a.size()), shuffled(a.size())})
      for (int d : {0, 4, 32, 256}) {
        CHECK(lookahead(a, v, d) == U(a.size()) * (a.size() + 1) / 2);
        sample(to_string(d), [&] { return lookahead(a, v, d); });
      }
    // Additional oracle
    {
      CHECK(lookahead({9, 1, 8}, {2, 2, 1}, 9) == 17);
    }
  });
  return status;
}
