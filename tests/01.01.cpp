#include "solution.hpp"
int main() { return run([] {
    int calls=0,ticks=0;
    CHECK(per_call(4,[&]{return 7*ticks++;},[&]{++calls;})==1.75);
    CHECK(calls==4 && ticks==2);
    rejects([]{per_call(0,now_ns,[]{});});
    rejects([]{int t=4; per_call(1,[&]{return --t;},[]{});});
    for (int n=1; n<=65536; n*=2)
        for(int r=0;r<11;++r)
            std::cout<<n<<','<<r<<','<<per_call(n,now_ns,[]{consume(0);})<<'\n';
}); }
