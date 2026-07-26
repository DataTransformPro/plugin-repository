#ifndef DTP_SERIESSUMMARY_H
#define DTP_SERIESSUMMARY_H

struct SeriesSummary {
    double min;
    double max;
    double n;
};

typedef std::shared_ptr<SeriesSummary> SeriesSummaryPtr;
#endif  // DTP_SERIESSUMMARY_H
