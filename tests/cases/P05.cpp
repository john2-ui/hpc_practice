#include "solution.hpp"
int main() {
  int status = run([] {
    int page = sysconf(_SC_PAGESIZE);
    auto p = (unsigned char *)mmap(nullptr, page * 2, PROT_READ | PROT_WRITE,
                                   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    CHECK(p != MAP_FAILED);
    CHECK(!mprotect(p + page, page, PROT_NONE));
    for (bool fast : {false, true})
      for (int n = 0; n < 129; n++) {
        auto s = p + page - n;
        memset(s, 9, n);
        vector<unsigned char> d(n + 2, 5);
        byte_engine(0, d.data() + 1, s, n, 0, fast);
        CHECK(byte_engine(3, d.data() + 1, s, n, 0, fast) == size_t(n));
        CHECK(byte_engine(4, nullptr, s, n, 8, fast) == size_t(n));
        byte_engine(2, d.data() + 1, s, n, 3, fast);
        CHECK(d.front() == 5 && d.back() == 5);
        if (n)
          CHECK(byte_engine(3, d.data() + 1, s, n, 0, fast) == 0);
      }
    munmap(p, 2 * page);
    unsigned char a[] = {1, 2, 3, 4};
    byte_engine(1, a + 1, a, 3, 0, true);
    CHECK(a[3] == 3);
  });
  return status;
}
