#define BENCH
#include "pack.cpp"
#include "../../include/common.hpp"

Vec direct(const Vec& x,const Vec& y,int m,int k,int n) {
    Vec c(m*n);
    for(int i=0;i<m;++i)
        for(int p=0;p<k;++p)
            for(int j=0;j<n;++j)
                c[i*n+j]+=x[i*k+p]*y[p*n+j];
    return c;
}

int main() {
    std::cout<<"m,k,n,mr,nr,reuse,round,direct_ns,pack_a_ns,pack_b_ns,core_ns,total_ns\n";
    std::mt19937 gen(907);
    for(auto shape : {std::array{61,67,73},std::array{8,257,16},std::array{96,96,96}}) {
        auto [m,k,n]=shape;
        Vec x(m*k),y(k*n);
        for(auto& v:x) v=(int(gen()%17)-8)/8.f;
        for(auto& v:y) v=(int(gen()%17)-8)/8.f;
        auto expected=direct(x,y,m,k,n);
        for(int mr:{4,8}) {
            Panel a{mr,0,{}},b{8,0,{}};
            a.pack(x,m,k,false); b.pack(y,n,k,true);
            CHECK(multiply(a,b,m,n)==expected);
            for(int repeat:{1,2,4,8,16}) for(int round=0;round<5;++round) {
                Tick baseline=0,A=0,B=0,core=0,total=0;
                auto plain=[&]{
                    auto t=now_ns();
                    for(int r=0;r<repeat;++r){
                        auto c=direct(x,y,m,k,n);
                        consume(reinterpret_cast<std::uintptr_t>(c.data()));
                    }
                    baseline=now_ns()-t;
                };
                auto packed=[&]{
                    auto t=now_ns();
                    b.pack(y,n,k,true);
                    B=now_ns()-t;
                    for(int r=0;r<repeat;++r) {
                        auto u=now_ns();
                        a.pack(x,m,k,false);
                        auto v=now_ns();
                        auto c=multiply(a,b,m,n);
                        consume(reinterpret_cast<std::uintptr_t>(c.data()));
                        core+=now_ns()-v;
                        A+=v-u;
                    }
                    total=now_ns()-t;
                };
                if(gen()%2){plain();packed();}else{packed();plain();}
                std::cout<<m<<','<<k<<','<<n<<','<<mr<<",8,"<<repeat<<','<<round<<','
                         <<baseline<<','<<A<<','<<B<<','<<core<<','<<total<<'\n';
            }
        }
    }
}
