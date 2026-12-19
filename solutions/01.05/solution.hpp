#pragma once
#include "common.hpp"
#include "schedule.hpp"
double quantile(std::vector<double> v,double q) {
    if(v.empty() || !(q>=0&&q<=1)) throw std::invalid_argument("quantile");
    for(double x:v) if(!std::isfinite(x)) throw std::invalid_argument("finite");
    std::sort(v.begin(),v.end());
    double p=q*(v.size()-1);
    auto i=std::size_t(p);
    return v[i]+(v[std::min(i+1,v.size()-1)]-v[i])*(p-i);
}

Stats summarize(const std::vector<Pair>& pairs,U seed,int repeats) {
    if(pairs.empty()||repeats<1) throw std::invalid_argument("data");
    std::vector<double> d,boot;
    for(auto p:pairs) d.push_back(p.b-p.a);
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<std::size_t> pick(0,d.size()-1);
    for(int j=0;j<repeats;++j) {
        std::vector<double> sample;
        for(std::size_t i=0;i<d.size();++i) sample.push_back(d[pick(rng)]);
        boot.push_back(quantile(sample,.5));
    }
    return {quantile(d,.5),quantile(d,.75)-quantile(d,.25),
            quantile(boot,.025),quantile(boot,.975)};
}
