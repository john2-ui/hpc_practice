#pragma once
#include "pool_api.hpp"
class Pool {
public:
    explicit Pool(std::size_t capacity) { throw std::logic_error("TODO 04.03"); }
    std::optional<std::size_t> allocate(std::size_t bytes) { throw std::logic_error("TODO 04.03"); }
    bool release(std::size_t offset) { throw std::logic_error("TODO 04.03"); }
    std::byte* data() { throw std::logic_error("TODO 04.03"); }
    std::vector<Block> blocks() const { throw std::logic_error("TODO 04.03"); }
    // Choose your own representation. Define these methods here or in included headers.
};
