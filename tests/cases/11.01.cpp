#include "solution.hpp"
int main() {
  int status = run([] {
    Spectrum a{1., 0., 0., 0.};
    CHECK(same(dft(a, false), Spectrum(4, 1.)));
    Spectrum x{{1, 1}, {2, -3}, {4, 0}};
    CHECK(same(dft(dft(x, false), true), x, 1e-10));
    CHECK(near(dft(Spectrum(8, 1.), false)[0].real(), 8));
    // Additional oracle
    {
      CHECK(same(dft({0., 1., 0., 0.}, false), Spectrum{1., Z(0, -1), -1., Z(0, 1)}));
    }
  });
  return status;
}
