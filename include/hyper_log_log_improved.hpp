#pragma once

#include "hyper_log_log.hpp"

class HyperLogLogImproved : public HyperLogLog {
public:
    explicit HyperLogLogImproved(unsigned B = 14);

    double estimate() const override;

private:
    static double bias_correction(double raw_estimate_over_m);
};
