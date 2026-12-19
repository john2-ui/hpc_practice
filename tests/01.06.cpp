#include "solution.hpp"
int main() { return run([] {
    CHECK(fingerprint("a")==0xaf63dc4c8601ec8cULL);
    Manifest m{"compiler \"X\"","-O3 -g",71,fingerprint("case"),{12,42,19}};
    auto raw=encode(m);
    CHECK(decode(raw)==m);
    auto n=m; n.samples={7}; CHECK(compatible(n,m));
    n.flags="-O2"; CHECK(!compatible(n,m));
    n=m; n.fingerprint++; CHECK(!compatible(n,m));
    rejects([&]{decode(raw+" 5");});
    rejects([&]{decode(raw.substr(0,raw.rfind(' ')));});
    rejects([]{decode("v2 invalid");});
    std::cout<<raw<<'\n';
}); }
