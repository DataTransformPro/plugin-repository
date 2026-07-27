#ifndef DTP_PLOTWIDGET_H
#define DTP_PLOTWIDGET_H
#include <QPaintEvent>
#include <QWidget>

#include "Axis.h"
#include "DataSeries.h"
#include "PlotType.h"

#include <QPainter>

/**
 * Actual plot of chart. Includes Any Axes
 */
class PlotWidget : public QWidget {
    Q_OBJECT
    std::vector<DataSeriesPtr> _xDataSeries;
    std::vector<DataSeriesPtr> _yDataSeries;
    std::vector<std::vector<std::string>> _xLabels;
    std::vector<std::vector<std::string>> _yLabels;
    QPainter _painter;
    Axis _xAxis;
    Axis _yAxis;
    PlotType _plotType = PlotType::Bar;
    int _yAxisWidth = 30;
    int _xAxisHeight = 30;
    QMargins _plotMargin = {30, 5, 5, 30};  // LTRB

   public:
    PlotWidget(PlotType plot, QWidget* parent = nullptr);
    ~PlotWidget() override = default;

    void addDataSeries(AxisType axis, const std::vector<std::string>& labels, const DataSeriesPtr& series);

    void addDataSeries(AxisType axis, const DataSeriesPtr& series);

   protected:
    void paintEvent(QPaintEvent* event) override;

   private:
    static int axisDigits(double n);
    void barPlot();
    void scatterPlot();

    void drawBars(QPainter& painter, double ppu, const DataSeriesPtr& values, const QLineF& xLine) const;

    static void drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label);

    void drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                           const std::vector<int>& ticks);

    void drawHorizontalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                           const std::vector<int>& ticks);

    PlotWidget(const PlotWidget&) = delete;
    PlotWidget(const PlotWidget&&) = delete;
    PlotWidget& operator=(const PlotWidget&) = delete;
    PlotWidget& operator=(const PlotWidget&&) = delete;
};

#endif  // DTP_PLOTWIDGET_H
