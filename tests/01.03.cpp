#include "solution.hpp"
int main() { return run([] {
    rejects([]{profile(0,2);}); rejects([]{profile(1,0);});
    for(auto n:{1,4097,1048576}) {
        auto t=profile(n,9);
        CHECK(t.sum==U(n)*(n+1)/2 && t.scans.size()==9);
        CHECK(t.alloc>=0 && t.init>=0);
        std::cout<<n<<','<<t.alloc<<','<<t.init;
        for(auto s:t.scans) { CHECK(s>=0); std::cout<<','<<s; }
        std::cout<<'\n';
    }
}); }
