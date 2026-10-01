#ifndef DTP_SCATTERPLOT_H
#define DTP_SCATTERPLOT_H
#include "Axis.h"
#include "DataSeries.h"
#include "Plot.h"

namespace plg::kde {

class ScatterPlot : public Plot {
    DataSeriesPtr _xData;
    DataSeriesPtr _yData;
    Axis _xAxis;
    Axis _yAxis;

   public:
    ScatterPlot(QWidget* parent = nullptr);
    ~ScatterPlot() override = default;

    void addDataSeries(AxisType axis, const DataSeriesPtr& series);

    void clear() override;

   protected:
    void paintEvent(QPaintEvent* event) override;

   private:
    ScatterPlot(const ScatterPlot&) = delete;
    ScatterPlot(ScatterPlot&&) noexcept = delete;
    ScatterPlot& operator=(const ScatterPlot&) = delete;
    ScatterPlot& operator=(ScatterPlot&&) noexcept = delete;
};

}  // namespace plg::kde

#endif  // DTP_SCATTERPLOT_H
