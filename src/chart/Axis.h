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

    // actual data-space value at each tick, in the same order as ticks() - round
    // numbers (multiples of the tick step), suitable for labelling directly
    std::vector<double> tickValues() const;

    // decimal places needed to display tickValues() cleanly, based on the tick
    // step size
    int tickDecimalPlaces() const;

    int tickCount() const { return _ticks; }

    void setLine(QLineF* line);
    void setSummary(const SeriesSummaryPtr& summary);

    Axis(const Axis&) = delete;
    Axis& operator=(const Axis&) = delete;

    Axis(Axis&& other) noexcept;
    Axis& operator=(Axis&& other) noexcept;

   private:
    double tickGap() const;
    int totalTicks() const;
};
#endif  // DTP_AXIS_H
