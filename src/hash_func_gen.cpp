#include "hash_func_gen.hpp"
#include <cstring>

namespace {
constexpr std::uint32_t FNV_OFFSET_BASIS = 2166136261u;
constexpr std::uint32_t FNV_PRIME = 16777619u;
}

HashFuncGen::hash_type HashFuncGen::hash(const void* data, std::size_t size) const {
    const unsigned char* p = static_cast<const unsigned char*>(data);
    std::uint32_t h = FNV_OFFSET_BASIS;
    for (std::size_t i = 0; i < size; ++i) {
        h ^= static_cast<std::uint32_t>(p[i]);
        h *= FNV_PRIME;
    }
    return h;
}

HashFuncGen::hash_type HashFuncGen::operator()(const std::string& s) const {
    return hash(s.data(), s.size());
}

std::vector<std::size_t> HashFuncGen::uniformity_test(const std::vector<std::string>& samples,
                                                      std::size_t num_buckets) const {
    std::vector<std::size_t> buckets(num_buckets, 0);
    if (samples.empty() || num_buckets == 0) {
        return buckets;
    }
    const double scale = static_cast<double>(num_buckets) / (1.0 + 0xFFFFFFFFu);
    for (const auto& s : samples) {
        std::uint32_t h = (*this)(s);
        auto b = static_cast<std::size_t>(static_cast<double>(h) * scale);
        if (b >= num_buckets) {
            b = num_buckets - 1;
        }
        ++buckets[b];
    }
    return buckets;
}
