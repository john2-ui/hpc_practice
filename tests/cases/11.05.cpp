#include "solution.hpp"
int main() {
  int status = run([] {
    auto v = signal(73);
    F h{1, 2, -3, 1};
    for (int b : {1, 7, 16, 100}) {
      int fd[2];
      CHECK(!pipe(fd));
      for (auto x : v)
        CHECK(write(fd[1], &x, 4) == 4);
      close(fd[1]);
      auto y = stream_conv(fd[0], h, b);
      close(fd[0]);
      CHECK(same(y, direct_conv(v, h)));
    }
  });
  return status;
}
