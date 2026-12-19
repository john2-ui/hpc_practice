#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {1, 2, 8, 128}) {
      Spectrum x(n);
      for (int j = 0; j < n; j++)
        x[j] = Z(j % 7, j % 3);
      auto y = fft(x, false);
      CHECK(same(fft(y, true), x, 1e-9));
      CHECK(near(y[0].real(), accumulate(x.begin(), x.end(), Z{}).real()));
    }
    rejects([] { fft(Spectrum(3), false); });
    // Additional oracle
    {
      Spectrum x(64);
      x[1] = 1;
      auto y = fft(x, false);
      for (int i = 0; i < 64; i++)
        CHECK(abs(y[i] - polar(1., -2 * pi_hpc * i / 64)) < 1e-8);
    }
  });
  return status;
}
