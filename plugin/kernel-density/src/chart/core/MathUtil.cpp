#include "MathUtil.h"

#include <cmath>  // Required for std::log10, std::ceil, and std::pow

namespace plg::kde {
double roundUpToPowerOf10(double num) {
    if (num <= 0) {
        return 1;  // Powers of 10 (10^0 = 1) typically handle positive values;
                   // adapt if needed
    }

    // smallest power of 10 strictly greater than num, so a num that is
    // itself an exact power of 10 (e.g. 1, 10, 100) still gets headroom
    double exponent = std::floor(std::log10(num)) + 1;
    return std::pow(10, exponent);
}
}  // namespace plg::kde