#include "solution.hpp"
int main() {
  int status = run([] {
    for (int n : {0, 3, 4099})
      for (int p : {1, 2, 7}) {
        auto x = split_jobs(n, p);
        CHECK(x.size() == size_t(n));
        for (int j = 0; j < p; j++)
          for (int i = n * j / p; i < n * (j + 1) / p; i++)
            CHECK(x[i] == j);
      }
    rejects([] { split_jobs(4, 0); });
  });
  return status;
}
