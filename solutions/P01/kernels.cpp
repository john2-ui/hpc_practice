#include "common.hpp"
#include <thread>
using Job = std::function<void()>;

Tick measure(const Job& job, int count, int delay) {
    auto start=now_ns();
    for(int i=0;i<count;++i) job();
    if(delay) std::this_thread::sleep_for(std::chrono::microseconds(delay));
    return now_ns()-start;
}

int calibrate(const Job& job) {
    int count=1;
    while(count<(1<<22) && measure(job,count,0)<200000) count*=2;
    return count;
}

int main(int argc, char** argv) {
    try {
        CHECK(argc==5);
        std::string name=argv[1];
        int n=std::stoi(argv[2]), delay=std::stoi(argv[4]);
        CHECK(n>0 && n<=10000 && delay>=0 && delay<=10000);
        std::mt19937_64 rng(std::stoull(argv[3]));
        std::vector<U> x(4096),y(4096,2),z(4096);
        std::iota(x.begin(),x.end(),U{1});
        U sum=0;
        std::map<std::string,Job> jobs{
            {"empty",[]{consume(0);}},
            {"copy",[&]{ std::copy(x.begin(),x.end(),z.begin());
                        consume(reinterpret_cast<std::uintptr_t>(z.data())); }},
            {"dot",[&]{sum=std::inner_product(x.begin(),x.end(),y.begin(),U{0});
                       consume(sum);}}
        };
        auto work=jobs.at(name);
        work();
        if(name=="copy") CHECK(x==z);
        if(name=="dot") CHECK(sum==4096ULL*4097);
        int count=calibrate(work);
        std::vector<std::string> order;
        for(int i=0;i<n;++i) order.push_back(i%2?"BA":"AB");
        std::shuffle(order.begin(),order.end(),rng);
        std::cout<<"pair,arm,count,ns\n";
        for(int i=0;i<n;++i) {
            Tick times[2];
            for(int j=0;j<2;++j)
                times[j]=measure(work,count,order[i][j]=='B'?delay:0);
            for(int j=0;j<2;++j)
                std::cout<<i<<','<<order[i][j]<<','<<count<<','<<times[j]<<'\n';
        }
        return 0;
    } catch(const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}
