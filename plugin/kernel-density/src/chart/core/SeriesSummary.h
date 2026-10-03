#ifndef DTP_SERIESSUMMARY_H
#define DTP_SERIESSUMMARY_H
#include <cstddef>

namespace plg::kde {

struct SeriesSummary {
    double min{};
    double max{};
    size_t n{};
};

}  // namespace plg::kde

#endif  // DTP_SERIESSUMMARY_H
