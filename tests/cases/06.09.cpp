#include "solution.hpp"
int main() {
  int status = run([] {
    F a;
    for (int i = -800; i <= 800; i++)
      a.push_back(i / 10.f);
    auto r = exp_range(a);
    for (size_t i = 0; i < a.size(); i++)
      CHECK(abs(r[i] / exp(double(a[i])) - 1) < 2e-6);
    rejects([] { exp_range({90}); });
    // Additional oracle
    {
      auto x = signal(4099);
      auto r = exp_range(x);
      for (size_t i = 0; i < x.size(); i++)
        CHECK(abs(r[i] / exp(double(x[i])) - 1) < 2e-6);
      sample("vector", [&] { return exp_range(x); });
    }
  });
  return status;
}
