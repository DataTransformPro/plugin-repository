#ifndef DTP_SERIESSUMMARY_H
#define DTP_SERIESSUMMARY_H
#include <cstddef>
#include <memory>

namespace plg::kde {

struct SeriesSummary {
    double min{};
    double max{};
    size_t n{};
};

using SeriesSummaryPtr = std::shared_ptr<SeriesSummary>;
}  // namespace plg::kde

#endif  // DTP_SERIESSUMMARY_H
