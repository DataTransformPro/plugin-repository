#ifndef DTP_BARPLOT_H
#define DTP_BARPLOT_H
#include "Plot.h"
#include "Axis.h"
#include "DataSeries.h"

namespace plg::kde {

class BarPlot : public Plot {
    DataSeriesPtr _data;
    std::vector<std::string> _labels;
    Axis _yAxis;

   public:
    explicit BarPlot(QWidget* parent = nullptr);
    ~BarPlot() override = default;

    void addDataSeries(const std::vector<std::string>& labels, const DataSeriesPtr& series);

    void clear() override;

    BarPlot(BarPlot&&) noexcept = delete;
    BarPlot& operator=(BarPlot&&) noexcept = delete;

   protected:
    void paintEvent(QPaintEvent* event) override;

   private:
    void drawBars(QPainter& painter, const QLineF& xLine) const;

    void drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label) const;

    BarPlot(const BarPlot&) = delete;
    BarPlot& operator=(const BarPlot&) = delete;
};

}  // namespace plg::kde

#endif  // DTP_BARPLOT_H
