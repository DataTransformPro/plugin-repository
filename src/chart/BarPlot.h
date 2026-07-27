#ifndef DTP_BARPLOT_H
#define DTP_BARPLOT_H
#include "Plot.h"
#include "Axis.h"
#include "DataSeries.h"
#include "Plot.h"

class BarPlot : public Plot {
    DataSeriesPtr _data;
    std::vector<std::string> _labels;
    Axis _xAxis;
    Axis _yAxis;

   public:
    BarPlot(QWidget* parent = nullptr);
    ~BarPlot() override = default;

    void addDataSeries(const std::vector<std::string>& labels, const DataSeriesPtr& series);

    BarPlot(BarPlot&&) noexcept = delete;
    BarPlot& operator=(BarPlot&&) noexcept = delete;

   protected:
    void paintEvent(QPaintEvent* event) override;

   private:
    void drawBars(QPainter& painter, double ppu, const QLineF& xLine) const;

    void drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label) const;

    BarPlot(const BarPlot&) = delete;
    BarPlot& operator=(const BarPlot&) = delete;

};

#endif  // DTP_BARPLOT_H
