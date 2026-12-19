#include "solution.hpp"
int main() {
  int status = run([] {
    for (bool b : {false, true}) {
      auto a = signal(1031);
      CHECK(near(dot4(a, a, b), inner_product(a.begin(), a.end(), a.begin(), 0.)));
      sample(to_string(b), [&] { return dot4(a, a, b); });
    }
    // Additional oracle
    {
      F a{-1, 0, 0, 0, 1 + 0x1p-23f, 0, 0, 0}, b{1, 0, 0, 0, 1 - 0x1p-23f, 0, 0, 0};
      cout << "rounding," << dot4(a, b, true) << "," << dot4(a, b, false) << endl;
    }
  });
  return status;
}
