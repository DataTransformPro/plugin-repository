#ifndef DTP_DUALAXISPLOT_H
#define DTP_DUALAXISPLOT_H
#include "Axis.h"
#include "DataSeries.h"
#include "Plot.h"

namespace plg::kde {

/**
 * A dual-axis plot displays two different data series on the same graph using separate vertical (y) or horizontal (x) axes.
 */
class DualAxisPlot : public Plot {
   protected:
    DataSeriesPtr _xData;
    DataSeriesPtr _yData;
    Axis _xAxis;
    Axis _yAxis;

   public:
    explicit DualAxisPlot(QWidget* parent = nullptr);
    ~DualAxisPlot() override = default;

    DualAxisPlot(const DualAxisPlot&) = delete;

    DualAxisPlot(DualAxisPlot&&) noexcept = delete;

    DualAxisPlot& operator=(const DualAxisPlot&) = delete;

    DualAxisPlot& operator=(DualAxisPlot&&) noexcept = delete;

    // sets the series for one axis, throwing std::invalid_argument if the other
    // axis already holds a series of a different size
    void addDataSeries(AxisType axis, const DataSeriesPtr& series);

    void clear() override;

   protected:
    // throws std::invalid_argument when both series are set but differ in size
    static void requireSameSize(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries);

    // lays out and draws the Y axis (left) and X axis (bottom) for _xData and
    // _yData with their ticks, in _axisColor. Both series must be set.
    // Returns the X axis line, whose p1 is the plot origin.
    QLineF layoutBothAxes(QPainter& painter);
};

}  // namespace plg::kde

#endif  // DTP_DUALAXISPLOT_H
