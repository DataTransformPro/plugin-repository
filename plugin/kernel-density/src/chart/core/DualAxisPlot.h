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
    Q_OBJECT
    DataSeriesPtr _xData;
    DataSeriesPtr _yData;
    Axis _xAxis;
    Axis _yAxis;

    // throws std::invalid_argument when both series are set but differ in size
    static void requireSameSize(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries);

   public:
    explicit DualAxisPlot(QWidget* parent = nullptr);
    ~DualAxisPlot() override = default;

    DualAxisPlot(const DualAxisPlot&) = delete;

    DualAxisPlot(DualAxisPlot&&) = delete;

    DualAxisPlot& operator=(const DualAxisPlot&) = delete;

    DualAxisPlot& operator=(DualAxisPlot&&) = delete;

    // sets the series for one axis, throwing std::invalid_argument if the other
    // axis already holds a series of a different size
    void addDataSeries(AxisType axis, const DataSeriesPtr& series);

    void clear() override;

   protected:
    // replaces both series together, validating them against each other rather
    // than against any previously held series; throws std::invalid_argument on a size mismatch
    void setSeries(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries);

    const DataSeriesPtr& xData() const {
        return _xData;
    }

    const DataSeriesPtr& yData() const {
        return _yData;
    }

    // true when both series are set and non-empty
    bool hasData() const {
        return _xData && _yData && _xData->size() > 0 && _yData->size() > 0;
    }

    const Axis& xAxis() const {
        return _xAxis;
    }

    const Axis& yAxis() const {
        return _yAxis;
    }

    // see Axis::setIncludeZeroBaseline(); applies to both axes
    void setIncludeZeroBaseline(bool includeZeroBaseline);

    // lays out and draws the Y axis (left) and X axis (bottom) for _xData and
    // _yData with their ticks, in _axisColor. Both series must be set.
    // Returns the X axis line, whose p1 is the plot origin.
    QLineF layoutBothAxes(QPainter& painter);
};

}  // namespace plg::kde

#endif  // DTP_DUALAXISPLOT_H
