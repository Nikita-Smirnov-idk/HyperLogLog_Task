#pragma once

#include <cstdint>
#include <string>
#include <vector>

class HashFuncGen {
public:
    using hash_type = std::uint32_t;

    HashFuncGen() = default;

    hash_type operator()(const std::string& s) const;

    hash_type hash(const void* data, std::size_t size) const;

    std::vector<std::size_t> uniformity_test(const std::vector<std::string>& samples,
                                             std::size_t num_buckets = 100) const;
};
