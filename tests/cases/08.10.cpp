#include "solution.hpp"
int main() {
  int status = run([] {
    auto f = tmpfile();
    CHECK(f);
    vector<unsigned char> x(10001, 11);
    CHECK(fwrite(x.data(), 1, x.size(), f) == x.size());
    fflush(f);
    for (bool b : {false, true}) {
      CHECK(file_sum(fileno(f), x.size(), b) == 110011);
      sample(to_string(b), [&] { return file_sum(fileno(f), x.size(), b); });
    }
    fclose(f);
  });
  return status;
}
