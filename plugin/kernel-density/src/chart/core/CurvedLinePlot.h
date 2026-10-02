#ifndef DTP_CURVEDLINEPLOT_H
#define DTP_CURVEDLINEPLOT_H
#include "Axis.h"
#include "DataSeries.h"
#include "Plot.h"

namespace plg::kde {

class CurvedLinePlot : public Plot {
    DataSeriesPtr _xData;
    DataSeriesPtr _yData;
    Axis _xAxis;
    Axis _yAxis;

   public:
    explicit CurvedLinePlot(QWidget* parent = nullptr);

    ~CurvedLinePlot() override = default;

    void addDataSeries(AxisType axis, const DataSeriesPtr& series);

    // replaces both series together, validating them against each other rather
    // than against any previously held series
    void setData(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries);

    void clear() override;

    CurvedLinePlot(const CurvedLinePlot&) = delete;

    CurvedLinePlot(CurvedLinePlot&&) noexcept = delete;

    CurvedLinePlot& operator=(const CurvedLinePlot&) = delete;

    CurvedLinePlot& operator=(CurvedLinePlot&&) noexcept = delete;

   protected:
    void paintEvent(QPaintEvent* event) override;

   private:
    void drawCurve(QPainter& painter, const QLineF& xLine) const;
};

}  // namespace plg::kde

#endif  // DTP_CURVEDLINEPLOT_H
