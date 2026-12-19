#include "solution.hpp"
int main() { return run([] {
    std::string order;
    phases([&]{order+='p';},[&]{order+='c';}); CHECK(order=="pc");
    rejects([&]{phases([]{throw std::invalid_argument("x");},[&]{order+='!';});});
    CHECK(order=="pc");
    for(int r=0;r<20;++r){
        std::vector<U> a; Tick t=0,u=0,v=0;
        phases([&]{t=now_ns();a.assign(1<<19,7);u=now_ns();},
               [&]{consume(std::accumulate(a.begin(),a.end(),U{0}));v=now_ns();});
        std::cout<<r<<','<<u-t<<','<<v-u<<'\n';
    }
}); }
