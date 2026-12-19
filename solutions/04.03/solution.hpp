#pragma once
#include "pool_api.hpp"
#include <list>

// Stable iterators simplify two-sided coalescing. Metadata lives outside the pool.
class Pool {
    std::vector<std::byte> bytes;
    std::list<Block> layout;
public:
    explicit Pool(std::size_t capacity) {
        if(!capacity || capacity%16) throw std::invalid_argument("capacity");
        bytes.resize(capacity);
        layout.push_back({0,capacity,true});
    }
    std::optional<std::size_t> allocate(std::size_t n) {
        if(!n || n>bytes.size()) return {};
        n=(n+15)/16*16;
        for(auto i=layout.begin();i!=layout.end();++i) {
            if(!i->free || i->size<n) continue;
            if(i->size>n) layout.insert(std::next(i),{i->offset+n,i->size-n,true});
            i->size=n;
            i->free=false;
            return i->offset;
        }
        return {};
    }
    bool release(std::size_t offset) {
        for(auto i=layout.begin();i!=layout.end();++i) {
            if(i->offset!=offset || i->free) continue;
            i->free=true;
            auto next=std::next(i);
            if(next!=layout.end() && next->free) {
                i->size+=next->size;
                layout.erase(next);
            }
            if(i!=layout.begin() && std::prev(i)->free) {
                std::prev(i)->size+=i->size;
                layout.erase(i);
            }
            return true;
        }
        return false;
    }
    std::byte* data() { return bytes.data(); }
    std::vector<Block> blocks() const { return {layout.begin(),layout.end()}; }
};
