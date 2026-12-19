#include "solution.hpp"
int main() { return run([] {
    CHECK(quantile({4,1,2,3},.25)==1.75);
    CHECK(quantile({4,1,2,3},1)==4);
    rejects([]{quantile({},0);}); rejects([]{quantile({1},2);});
    rejects([]{summarize({},1,99);});
    auto c=summarize({{5,2},{6,3}},1,50);
    CHECK(c.median==-3 && c.low==-3 && c.high==-3 && c.iqr==0);
    std::vector<Pair> a{{5,5},{5,6},{5,7},{5,8},{5,1005}};
    auto r=summarize(a,7,2000);
    CHECK(r.median==2 && r.iqr==2 && r.low<=2 && r.high>=2);
    CHECK(summarize(a,7,2000).high==r.high && a.back().b==1005);
    std::cout<<r.median<<','<<r.iqr<<','<<r.low<<','<<r.high<<'\n';
}); }
