#include "solution.hpp"
int main(){return run([]{
    rejects([]{ Pool invalid(31); });
    Pool p(1024);
    CHECK(!p.allocate(0) && !p.allocate(std::size_t(-1)));
    auto data=p.data();
    std::map<std::size_t,std::size_t> live;
    std::mt19937 gen(43);
    std::array<bool,64> occupied{};
    for(int t=0;t<5000;++t){
        if(live.empty() || gen()%100<57){
            std::size_t n=1+gen()%191, count=(n+15)/16;
            std::optional<std::size_t> expected;
            for(std::size_t j=0;j+count<=64;++j){
                if(std::none_of(occupied.begin()+j,occupied.begin()+j+count,[](bool v){return v;})){
                    expected=j*16;
                    std::fill_n(occupied.begin()+j,count,true);
                    break;
                }
            }
            auto actual=p.allocate(n); CHECK(actual==expected);
            if(actual){
                live[*actual]=count*16;
                std::fill_n(data+*actual,count*16,std::byte(*actual/16));
            }
        } else {
            auto it=std::next(live.begin(),gen()%live.size());
            auto off=it->first;
            CHECK(!p.release(off+1) && p.release(off) && !p.release(off));
            std::fill_n(occupied.begin()+off/16,it->second/16,false);
            live.erase(it);
        }
        std::size_t pos=0;
        bool last=false;
        CHECK(data==p.data());
        for(auto b:p.blocks()){
            CHECK(b.offset==pos && b.size && b.size%16==0 && b.size<=1024-pos);
            CHECK(!(last && b.free));
            if(!b.free) CHECK(live.at(pos)==b.size);
            for(std::size_t k=pos;k<pos+b.size;++k){
                CHECK(occupied[k/16]!=b.free);
                if(!b.free) CHECK(data[k]==std::byte(pos/16));
            }
            last=b.free;
            pos+=b.size;
        }
        CHECK(pos==1024);
    }
    for(auto [off,n]:live){ (void)n; CHECK(p.release(off)); }
    CHECK(p.blocks().size()==1 && p.allocate(1024)==0);
});}
