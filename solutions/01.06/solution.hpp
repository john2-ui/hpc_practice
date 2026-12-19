#pragma once
#include "common.hpp"
#include "manifest.hpp"
U fingerprint(const std::string& data) {
    U hash=14695981039346656037ULL;
    for(unsigned char c:data) hash=(hash^c)*1099511628211ULL;
    return hash;
}

std::string encode(const Manifest& m) {
    std::ostringstream out;
    out<<"v1 "<<std::quoted(m.compiler)<<' '<<std::quoted(m.flags)
       <<' '<<m.seed<<' '<<m.fingerprint<<' '<<m.samples.size();
    for(auto t:m.samples) out<<' '<<t;
    return out.str();
}

Manifest decode(const std::string& data) {
    std::istringstream in(data);
    std::string tag; Manifest m{}; int n;
    if(!(in>>tag>>std::quoted(m.compiler)>>std::quoted(m.flags)
         >>m.seed>>m.fingerprint>>n) || tag!="v1" || n<1 || n>1000000)
        throw std::invalid_argument("header");
    while(n--) {
        Tick t;
        if(!(in>>t) || t<0) throw std::invalid_argument("sample");
        m.samples.push_back(t);
    }
    if(in>>tag) throw std::invalid_argument("trailing data");
    return m;
}

bool compatible(const Manifest& a,const Manifest& b) {
    return a.compiler==b.compiler && a.flags==b.flags &&
        a.seed==b.seed && a.fingerprint==b.fingerprint;
}
