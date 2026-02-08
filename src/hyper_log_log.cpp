#include "hyper_log_log.hpp"
#include <algorithm>
#include <numeric>

HyperLogLog::HyperLogLog(unsigned B) : B_(B), m_(1u << B), registers_(m_, 0) {}

unsigned HyperLogLog::rho(std::uint32_t w, unsigned bits) {
    if (w == 0) {
        return bits + 1;
    }
    unsigned leading_zeros = 0;
    std::uint32_t mask = 1u << (bits - 1);
    while (mask && (w & mask) == 0) {
        ++leading_zeros;
        mask >>= 1;
    }
    return leading_zeros + 1;
}

void HyperLogLog::add(const std::string& x) {
    add_hash(hasher_(x));
}

void HyperLogLog::add_hash(HashFuncGen::hash_type h) {
    const unsigned L = 32 - B_;
    std::uint32_t index = h >> L;
    if (index >= m_) {
        index = m_ - 1;
    }
    std::uint32_t w = h & ((1u << L) - 1);
    unsigned v = rho(w, L);
    if (v > registers_[index]) {
        registers_[index] = static_cast<std::uint8_t>(v);
    }
}

double HyperLogLog::alpha_m(std::size_t m) {
    switch (m) {
        case 16: return 0.673;
        case 32: return 0.697;
        case 64: return 0.709;
        default: return 0.7213 / (1.0 + 1.079 / static_cast<double>(m));
    }
}

double HyperLogLog::raw_estimate() const {
    double sum = 0;
    for (std::size_t i = 0; i < m_; ++i) {
        sum += std::pow(2.0, -static_cast<double>(registers_[i]));
    }
    return alpha_m(m_) * static_cast<double>(m_) * static_cast<double>(m_) / sum;
}

double HyperLogLog::estimate() const {
    double sum = 0;
    int zeros = 0;
    for (std::size_t i = 0; i < m_; ++i) {
        sum += std::pow(2.0, -static_cast<double>(registers_[i]));
        if (registers_[i] == 0) {
            ++zeros;
        }
    }
    double Z = sum;
    double E = alpha_m(m_) * static_cast<double>(m_) * static_cast<double>(m_) / Z;

    if (E <= 2.5 * static_cast<double>(m_) && zeros > 0) {
        E = static_cast<double>(m_) * std::log(static_cast<double>(m_) / static_cast<double>(zeros));
    }
    const double two_32 = 4294967296.0;
    if (E > two_32 / 30.0) {
        E = -two_32 * std::log(1.0 - E / two_32);
    }
    return E;
}

void HyperLogLog::reset() {
    std::fill(registers_.begin(), registers_.end(), 0);
}
