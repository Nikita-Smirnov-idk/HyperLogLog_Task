#include "random_stream_gen.hpp"
#include "hash_func_gen.hpp"
#include "hyper_log_log.hpp"
#include "hyper_log_log_improved.hpp"
#include "exact_counter.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <filesystem>

namespace {

constexpr unsigned STEP_PCT = 10;
constexpr unsigned B = 14;
const std::vector<std::size_t> STREAM_SIZES = {10'000, 50'000, 100'000};
constexpr int NUM_RUNS = 25;

template<typename HLL>
void run_single_stream_impl(const std::vector<std::string>& stream,
                            const std::vector<std::size_t>& indices,
                            std::vector<double>& exact_vals,
                            std::vector<double>& estimate_vals) {
    exact_vals.clear();
    estimate_vals.clear();
    exact_vals.reserve(indices.size());
    estimate_vals.reserve(indices.size());

    ExactCounter exact;
    HLL hll(B);

    for (std::size_t k = 0; k < indices.size(); ++k) {
        std::size_t end = indices[k];
        std::size_t start = (k == 0) ? 0 : indices[k - 1];
        for (std::size_t i = start; i < end; ++i) {
            exact.add(stream[i]);
            hll.add(stream[i]);
        }
        exact_vals.push_back(static_cast<double>(exact.count()));
        estimate_vals.push_back(hll.estimate());
    }
}

void run_single_stream(const std::vector<std::string>& stream,
                       const std::vector<std::size_t>& indices,
                       std::vector<double>& exact_vals,
                       std::vector<double>& estimate_vals) {
    run_single_stream_impl<HyperLogLog>(stream, indices, exact_vals, estimate_vals);
}

template<typename HLL>
void run_experiments_impl(std::ostream& log,
                         const char* prefix) {
    RandomStreamGen gen(12345);

    for (std::size_t stream_size : STREAM_SIZES) {
        auto indices = RandomStreamGen::split_indices(stream_size, STEP_PCT);
        const std::size_t num_steps = indices.size();

        std::ofstream f_graph1(std::string("data/") + prefix + "graph1_n" + std::to_string(stream_size) + ".csv");
        std::ofstream f_graph2(std::string("data/") + prefix + "graph2_n" + std::to_string(stream_size) + ".csv");
        f_graph1 << "step,size_pct,size,exact,estimate\n";
        f_graph2 << "step,size_pct,size,mean_estimate,std_estimate,mean_exact\n";

        std::vector<std::vector<double>> all_exact(num_steps);
        std::vector<std::vector<double>> all_estimate(num_steps);
        for (std::size_t s = 0; s < num_steps; ++s) {
            all_exact[s].reserve(NUM_RUNS);
            all_estimate[s].reserve(NUM_RUNS);
        }

        for (int run = 0; run < NUM_RUNS; ++run) {
            auto stream = gen.generate(stream_size);
            std::vector<double> exact_vals, estimate_vals;
            run_single_stream_impl<HLL>(stream, indices, exact_vals, estimate_vals);

            for (std::size_t s = 0; s < num_steps; ++s) {
                all_exact[s].push_back(exact_vals[s]);
                all_estimate[s].push_back(estimate_vals[s]);
            }

            if (run == 0) {
                for (std::size_t s = 0; s < num_steps; ++s) {
                    double pct = 100.0 * indices[s] / stream_size;
                    f_graph1 << s << "," << pct << "," << indices[s] << ","
                             << exact_vals[s] << "," << estimate_vals[s] << "\n";
                }
            }
        }

        for (std::size_t s = 0; s < num_steps; ++s) {
            double mean_est = 0, mean_exact = 0;
            for (int r = 0; r < NUM_RUNS; ++r) {
                mean_est += all_estimate[s][r];
                mean_exact += all_exact[s][r];
            }
            mean_est /= NUM_RUNS;
            mean_exact /= NUM_RUNS;
            double var = 0;
            for (int r = 0; r < NUM_RUNS; ++r) {
                var += (all_estimate[s][r] - mean_est) * (all_estimate[s][r] - mean_est);
            }
            double std_est = (NUM_RUNS > 1) ? std::sqrt(var / (NUM_RUNS - 1)) : 0;
            double pct = 100.0 * indices[s] / stream_size;
            f_graph2 << s << "," << pct << "," << indices[s] << ","
                     << mean_est << "," << std_est << "," << mean_exact << "\n";
        }

        log << "Stream size " << stream_size << ": wrote " << prefix << "graph1 and graph2 CSVs\n";
    }
}

void run_experiments(std::ostream& log) {
    run_experiments_impl<HyperLogLog>(log, "");
    run_experiments_impl<HyperLogLogImproved>(log, "improved_");
}

void test_hash_uniformity(std::ostream& log) {
    RandomStreamGen gen(42);
    HashFuncGen hasher;
    auto samples = gen.generate(50000);
    auto buckets = hasher.uniformity_test(samples, 100);
    std::size_t min_b = buckets[0], max_b = buckets[0];
    for (std::size_t b : buckets) {
        if (b < min_b) {
            min_b = b;
        }
        if (b > max_b) {
            max_b = b;
        }
    }
    double mean = 50000.0 / 100;
    log << "Hash uniformity (100 buckets, 50000 samples): min=" << min_b
        << " max=" << max_b << " expected mean=" << mean << "\n";
}

void test_B_values(std::ostream& log) {
    RandomStreamGen gen(999);
    auto stream = gen.generate(50000);
    std::vector<unsigned> B_vals = {10, 12, 14, 16};
    log << "B\tm\testimate\trelative_err(%)\n";
    ExactCounter exact;
    for (const auto& s : stream) {
        exact.add(s);
    }
    double true_count = static_cast<double>(exact.count());

    for (unsigned b : B_vals) {
        HyperLogLog hll(b);
        for (const auto& s : stream) {
            hll.add(s);
        }
        double est = hll.estimate();
        double rel = 100.0 * (est - true_count) / true_count;
        log << b << "\t" << (1u << b) << "\t" << est << "\t" << rel << "%\n";
    }
}

}

int main() {
    std::filesystem::create_directories("data");
    std::cout << "HyperLogLog experiment: creating data/ and writing CSVs...\n";
    std::ofstream log("data/experiment_log.txt");
    log << "B = " << B << " (m = " << (1u << B) << "), step = " << STEP_PCT << "%, runs = " << NUM_RUNS << "\n";

    test_hash_uniformity(log);
    test_B_values(log);
    run_experiments(log);

    std::cout << "Done. Check data/ directory and run: python3 scripts/plot_results.py\n";
    return 0;
}
