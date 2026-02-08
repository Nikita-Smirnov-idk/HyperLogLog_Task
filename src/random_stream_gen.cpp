#include "random_stream_gen.hpp"
#include <algorithm>

const char RandomStreamGen::charset_[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";
constexpr std::size_t charset_size =
    sizeof("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") - 1;

RandomStreamGen::RandomStreamGen(std::uint64_t seed) : gen_(static_cast<unsigned>(seed)) {}

char RandomStreamGen::random_char() {
    std::uniform_int_distribution<std::size_t> dist(0, charset_size - 1);
    return charset_[dist(gen_)];
}

std::string RandomStreamGen::random_string() {
    int len = len_dist_(gen_);
    std::string s;
    s.reserve(static_cast<std::size_t>(len));
    for (int i = 0; i < len; ++i) {
        s += random_char();
    }
    return s;
}

std::vector<std::string> RandomStreamGen::generate(std::size_t n) {
    std::vector<std::string> stream;
    stream.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        stream.push_back(random_string());
    }
    return stream;
}

std::vector<std::size_t> RandomStreamGen::split_indices(std::size_t n, unsigned step_pct) {
    if (step_pct == 0) {
        step_pct = 1;
    }
    if (step_pct > 100) {
        step_pct = 100;
    }
    std::size_t step = n * step_pct / 100;
    if (step == 0) {
        step = 1;
    }
    std::vector<std::size_t> indices;
    indices.push_back(0);
    for (std::size_t end = step; end < n; end += step) {
        indices.push_back(end);
    }
    if (indices.back() != n) {
        indices.push_back(n);
    }
    return indices;
}
