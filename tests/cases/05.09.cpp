#include "solution.hpp"
int main() {
  int status = run([] {
    vector<unsigned char> v(65, 3);
    for (int j = 0; j <= 65; j++) {
      if (j < 65)
        v[j] = 2;
      CHECK(find_byte(v.data(), 65, 2) == size_t(j));
      if (j < 65)
        v[j] = 3;
    }
    CHECK(find_byte(nullptr, 0, 3) == 0);
    v[1] = v[39] = 9;
    CHECK(find_byte(v.data(), 65, 9) == 1);
    // Additional oracle
    {
      int pg = sysconf(_SC_PAGESIZE);
      auto a = (unsigned char *)mmap(nullptr, 2 * pg, PROT_READ | PROT_WRITE,
                                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
      CHECK(a != MAP_FAILED);
      CHECK(mprotect(a + pg, pg, PROT_NONE) == 0);
      for (int n = 0; n < 65; n++)
        CHECK(find_byte(a + pg - n, n, 1) == size_t(n));
      munmap(a, 2 * pg);
    }
  });
  return status;
}
