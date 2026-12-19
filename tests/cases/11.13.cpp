#include "solution.hpp"
int main() {
  int status = run([] {
    Spectrum x(16);
    x[1] = 1;
    auto y = apple_fft(x);
    for (int j = 0; j < 16; j++)
      CHECK(abs(y[j] - polar(1., -2 * pi_hpc * j / 16)) < 1e-8);
  });
  return status;
}
