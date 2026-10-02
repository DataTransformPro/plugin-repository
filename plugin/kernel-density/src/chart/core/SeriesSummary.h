#ifndef DTP_SERIESSUMMARY_H
#define DTP_SERIESSUMMARY_H
#include <cstddef>
#include <memory>

namespace plg::kde {

struct SeriesSummary {
    double min;
    double max;
    size_t n;
};

typedef std::shared_ptr<SeriesSummary> SeriesSummaryPtr;
}  // namespace plg::kde

#endif  // DTP_SERIESSUMMARY_H
