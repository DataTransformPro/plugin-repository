#ifndef DTP_SERIESSUMMARY_H
#define DTP_SERIESSUMMARY_H

namespace plg::kde {

struct SeriesSummary {
    double min;
    double max;
    double n;
};

typedef std::shared_ptr<SeriesSummary> SeriesSummaryPtr;
}  // namespace plg::kde

#endif  // DTP_SERIESSUMMARY_H
