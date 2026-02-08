#pragma once

#include "hash_func_gen.hpp"
#include <vector>
#include <cstdint>
#include <cmath>
#include <string>

class HyperLogLog {
public:
    explicit HyperLogLog(unsigned B = 14);

    void add(const std::string& x);
    void add_hash(HashFuncGen::hash_type h);

    virtual double estimate() const;

    std::size_t register_count() const { return m_; }
    unsigned B() const { return B_; }

    void reset();

protected:
    unsigned B_;
    std::size_t m_;
    std::vector<std::uint8_t> registers_;
    HashFuncGen hasher_;

    static double alpha_m(std::size_t m);
    static unsigned rho(std::uint32_t w, unsigned bits);
    double raw_estimate() const;
};
