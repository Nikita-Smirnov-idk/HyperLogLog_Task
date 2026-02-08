#pragma once

#include <string>
#include <vector>
#include <random>
#include <cstddef>
#include <cstdint>
#include <functional>

class RandomStreamGen {
public:
    using value_type = std::string;

    explicit RandomStreamGen(std::uint64_t seed = 0);

    std::vector<std::string> generate(std::size_t n);

    static std::vector<std::size_t> split_indices(std::size_t n, unsigned step_pct);

    template<typename Stream>
    static void process_part(const Stream& stream, std::size_t begin_idx, std::size_t end_idx,
                            const std::function<void(const std::string&)>& f) {
        for (std::size_t i = begin_idx; i < end_idx && i < stream.size(); ++i) {
            f(stream[i]);
        }
    }

private:
    std::mt19937 gen_;
    std::uniform_int_distribution<int> len_dist_{1, 30};
    static const char charset_[];

    char random_char();
    std::string random_string();
};
