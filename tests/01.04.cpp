#include "solution.hpp"
int main() { return run([] {
    rejects([]{schedule(-1,1);});
    for(int n:{1,2,13,1000}) {
        auto v=schedule(n,77); CHECK(v==schedule(n,77) && int(v.size())==n);
        int a=0;
        for(auto& s:v){CHECK(s=="AB"||s=="BA"); a+=s=="AB";}
        CHECK(std::abs(n-2*a)<=1);
    }
    CHECK(schedule(40,7)!=schedule(40,8));
    auto task=[](){auto t=now_ns(); for(U i=0;i<5000;++i)consume(i);return now_ns()-t;};
    for(auto& p:schedule(31,42)) {
        auto first=task(); auto second=task();
        std::cout<<p<<','<<first<<','<<second<<'\n';
    }
}); }
