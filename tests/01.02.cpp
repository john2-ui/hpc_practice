#include "solution.hpp"
void discarded(const std::vector<U>& v) { (void)checksum(v); }
int main() { return run([] {
    CHECK(checksum({})==1); CHECK(checksum({1,2})==1124);
    U r=1; std::vector<U> v;
    for(U i=0;i<4096;++i) {v.push_back(i*i); r=r*33+i*i;}
    CHECK(checksum(v)==r);
    auto a=now_ns();
    for(int i=0;i<1000;++i) measured(v);
    std::cout<<"consumed_ns="<<now_ns()-a<<'\n';
}); }
