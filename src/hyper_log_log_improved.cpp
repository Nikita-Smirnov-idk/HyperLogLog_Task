#include "hyper_log_log_improved.hpp"
#include <algorithm>
#include <cmath>

HyperLogLogImproved::HyperLogLogImproved(unsigned B) : HyperLogLog(B) {}

double HyperLogLogImproved::bias_correction(double raw_estimate_over_m) {
    if (raw_estimate_over_m <= 0 || raw_estimate_over_m > 5.0) {
        return 1.0;
    }
    static const double knots[] = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 4.0, 5.0};
    static const double factors[] = {1.18, 1.10, 1.06, 1.04, 1.03, 1.02, 1.01, 1.0};
    constexpr std::size_t n = sizeof(knots) / sizeof(knots[0]);
    if (raw_estimate_over_m <= knots[0]) {
        return factors[0];
    }
    for (std::size_t i = 0; i + 1 < n; ++i) {
        if (raw_estimate_over_m <= knots[i + 1]) {
            double t = (raw_estimate_over_m - knots[i]) / (knots[i + 1] - knots[i]);
            return factors[i] * (1.0 - t) + factors[i + 1] * t;
        }
    }
    return factors[n - 1];
}

double HyperLogLogImproved::estimate() const {
    double sum = 0;
    int zeros = 0;
    for (std::size_t i = 0; i < register_count(); ++i) {
        sum += std::pow(2.0, -static_cast<double>(registers_[i]));
        if (registers_[i] == 0) {
            ++zeros;
        }
    }
    double Z = sum;
    const std::size_t m = register_count();
    double E_raw = alpha_m(m) * static_cast<double>(m) * static_cast<double>(m) / Z;

    double E = E_raw;
    if (E_raw <= 5.0 * static_cast<double>(m)) {
        E = E_raw * bias_correction(E_raw / static_cast<double>(m));
    }
    if (E <= 2.5 * static_cast<double>(m) && zeros > 0) {
        double linear = static_cast<double>(m) * std::log(static_cast<double>(m) / static_cast<double>(zeros));
        E = (E < linear) ? E : linear;
    }
    const double two_32 = 4294967296.0;
    if (E > two_32 / 30.0) {
        E = -two_32 * std::log(1.0 - E / two_32);
    }
    return E;
}
