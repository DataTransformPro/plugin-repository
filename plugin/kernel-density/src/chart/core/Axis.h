#ifndef DTP_AXIS_H
#define DTP_AXIS_H
#include <qline.h>

#include "DataSeries.h"

enum class AxisType { X, Y };

/*
 * Manage all
 *
 * axis calculations
 **/
class Axis {
    QLineF* _line = nullptr;              // do not own
    SeriesSummaryPtr _summary = nullptr;  // do not own
    size_t _ticks = -1;

   public:
    Axis();
    Axis(QLineF* line, const SeriesSummaryPtr& summary);
    ~Axis() = default;

    // scaled correctly for axis length
    std::vector<int> ticks();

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

    int tickCount() const {
        return _ticks;
    }

    void setLine(QLineF* line);
    void setSummary(const SeriesSummaryPtr& summary);

    Axis(const Axis&) = delete;
    Axis& operator=(const Axis&) = delete;

    Axis(Axis&& other) noexcept;
    Axis& operator=(Axis&& other) noexcept;

   private:
    double tickGap() const;
    int totalTicks() const;

    // value that sits at the very start (pixel 0) of the axis line - 0 when the
    // series is all non-negative (preserving the original zero-baseline axis),
    // or the series' own minimum when it dips below zero
    double baseline() const;
};
#endif  // DTP_AXIS_H
