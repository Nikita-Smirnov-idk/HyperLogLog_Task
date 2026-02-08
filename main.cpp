#include "random_stream_gen.hpp"
#include "hash_func_gen.hpp"
#include "hyper_log_log.hpp"
#include "exact_counter.hpp"
#include <iostream>
#include <vector>

int main() {
    RandomStreamGen gen(42);
    auto stream = gen.generate(1000);
    auto indices = RandomStreamGen::split_indices(stream.size(), 10);

    ExactCounter exact;
    HyperLogLog hll(14);
    for (std::size_t i = 0; i < stream.size(); ++i) {
        exact.add(stream[i]);
        hll.add(stream[i]);
    }

    std::cout << "Exact unique count: " << exact.count() << "\n";
    std::cout << "HyperLogLog estimate: " << hll.estimate() << "\n";
    std::cout << "Run hyperloglog_experiment for full analysis and CSV output.\n";
    return 0;
}
