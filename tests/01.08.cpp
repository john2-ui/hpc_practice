#include "solution.hpp"
int main() { return run([] {
    auto d=delta({2,3,4,5},{3,5,7,9});
    CHECK(d.voluntary==1 && d.involuntary==2 && d.minor==3 && d.major==4);
    rejects([]{delta({1,0,0,0},{0,0,0,0});});
    std::vector<U> v(1<<20,1);
    for(int i=0;i<40;++i){
        auto a=snapshot(); auto start=now_ns();
        consume(std::accumulate(v.begin(),v.end(),U{0}));
        auto ns=now_ns()-start; auto b=delta(a,snapshot());
        std::cout<<i<<','<<ns<<','<<b.voluntary<<','<<b.involuntary<<','
                 <<b.minor<<','<<b.major<<'\n';
    }
}); }
