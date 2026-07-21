#include "MathUtil.h"

#include <cmath> // Required for std::log10, std::ceil, and std::pow

namespace dtp {
    double roundUpToPowerOf10(double num) {
        if (num <= 0) {
            return 1; // Powers of 10 (10^0 = 1) typically handle positive values; adapt if needed
        }
        if (num == 1)
            return 0.1;

        double exponent = std::ceil(std::log10(num));
        return std::pow(10, exponent);
    }
}