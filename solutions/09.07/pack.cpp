#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>
using Vec=std::vector<float>;

// Logical rows are groups of lanes, logical columns are reduction indices.
struct Panel {
    int width, depth;
    Vec data;
    float& at(int row,int k) {
        return data[(row/width*depth+k)*width+row%width];
    }
    void resize(int rows,int k) {
        depth=k;
        data.assign(((rows+width-1)/width)*k*width,0.f);
    }
    void pack(const Vec& src,int rows,int k,bool transposed) {
        resize(rows,k);
        for(int i=0;i<rows;++i)
            for(int p=0;p<k;++p)
                at(i,p)=src[transposed?p*rows+i:i*k+p];
    }
    Vec unpack(int rows,bool transposed) {
        Vec dst(rows*depth);
        for(int i=0;i<rows;++i)
            for(int p=0;p<depth;++p)
                dst[transposed?p*rows+i:i*depth+p]=at(i,p);
        return dst;
    }
};

Vec multiply(Panel& a,Panel& b,int m,int n) {
    Vec c(m*n);
    for(int i=0;i<m;i+=a.width)
        for(int j=0;j<n;j+=b.width){
            float tile[8][8]{};
            for(int p=0;p<a.depth;++p)
                for(int r=0;r<a.width;++r)
                    for(int s=0;s<b.width;++s)
                        tile[r][s]+=a.at(i+r,p)*b.at(j+s,p);
            for(int r=0;r<std::min(a.width,m-i);++r)
                for(int s=0;s<std::min(b.width,n-j);++s)
                    c[(i+r)*n+j+s]=tile[r][s];
        }
    return c;
}
#ifndef BENCH
int main(){
    int m,k,n;
    if(!(std::cin>>m>>k>>n) || std::min({m,k,n})<1 || std::max({m,k,n})>4096) return 1;
    Vec x(m*k),y(k*n);
    for(float& v:x) if(!(std::cin>>v)) return 1;
    for(float& v:y) if(!(std::cin>>v)) return 1;
    Panel a{4,0,{}}, b{8,0,{}};
    a.pack(x,m,k,false); b.pack(y,n,k,true);
    std::cout<<std::setprecision(9);
    for(auto& v:{a.unpack(m,false),b.unpack(n,true),multiply(a,b,m,n)})
        for(float value:v) std::cout<<value<<'\n';
}
#endif
