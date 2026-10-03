#ifndef DTP_AXIS_H
#define DTP_AXIS_H
#include <QLineF>
#include <optional>

#include "DataSeries.h"

namespace plg::kde {

enum class AxisType { X, Y };

// Maps a series summary onto an axis line: baseline, tick spacing, tick positions and labels
class Axis {
    QLineF _line;
    std::optional<SeriesSummary> _summary;  // snapshot of the series summary taken at the last layout
    bool _includeZeroBaseline = true;

   public:
    Axis() = default;
    Axis(const QLineF& line, const SeriesSummary& summary);
    ~Axis() = default;

    // scaled correctly for axis length - when setIncludeZeroBaseline(false) is
    // in effect and the series' minimum is itself a multiple of the tick step,
    // includes a tick at pixel 0 so that minimum gets labelled
    std::vector<int> ticks() const;

    // pixel count for unit value in summary data
    double pixelsPerUnit() const;

    // pixel offset from the axis line's start for an arbitrary data-space value,
    // accounting for a non-zero baseline when the summary's min is negative
    double toPixelOffset(double value) const;

    // actual data-space value at each tick, in the same order as ticks() - round
    // numbers (multiples of the tick step), suitable for labelling directly
    std::vector<double> tickValues() const;

    // decimal places needed to display tickValues() cleanly, based on the tick
    // step size
    int tickDecimalPlaces() const;

    // number of entries ticks() returns; 0 when no summary has been set
    size_t tickCount() const;

    void setLine(const QLineF& line);
    void setSummary(const SeriesSummary& summary);

    // when true (the default), the axis baseline is 0 unless the series dips
    // below zero; when false, the axis always starts at the series' own
    // minimum, regardless of sign
    void setIncludeZeroBaseline(bool includeZeroBaseline);

    Axis(const Axis&) = delete;
    Axis& operator=(const Axis&) = delete;

    Axis(Axis&&) noexcept = default;
    Axis& operator=(Axis&&) noexcept = default;

   private:
    double tickGap() const;
    int totalTicks() const;

    // distance from baseline() up to the first multiple of tickGap(), in data
    // units; 0 when the baseline already sits on one
    double firstTickOffset() const;

    // value that sits at the very start (pixel 0) of the axis line - see
    // setIncludeZeroBaseline()
    double baseline() const;
};
}  // namespace plg::kde

#endif  // DTP_AXIS_H
