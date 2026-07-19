#ifndef DTP_PLOTWIDGET_H
#define DTP_PLOTWIDGET_H
#include <QPaintEvent>
#include <QWidget>

#include "Axis.h"
#include "DataSeries.h"
#include "PlotType.h"

/**
 * Actual plot of chart. Includes Any Axes
 */
class PlotWidget : public QWidget {
    Q_OBJECT
    std::vector<DataSeriesPtr> _xDataSeries;
    std::vector<DataSeriesPtr> _yDataSeries;
    std::vector<std::vector<std::string>> _xLabels;
    std::vector<std::vector<std::string>> _yLabels;
    Axis _xAxis;
    Axis _yAxis;
    PlotType _plotType = PlotType::Bar;
    int _yAxisWidth = 30;
    int _xAxisHeight = 30;
    QMargins _plotMargin = {35, 5, 30, 5}; // LTBR

public:
    PlotWidget(PlotType plot, QWidget* parent = nullptr);
    ~PlotWidget() override = default;

    void addDataSeries(AxisType axis, const std::vector<std::string>& labels, const DataSeriesPtr& series);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void barPlot();
    void barPlot2();
    void scatterPlot();

    static void drawTicks(QPainter& painter, double tickName, const QLineF& line, const std::vector<int>& ticks);

    PlotWidget(const PlotWidget&) = delete;
    PlotWidget(const PlotWidget&&) = delete;;
    PlotWidget& operator=(const PlotWidget&) = delete;
    PlotWidget& operator=(const PlotWidget&&) = delete;
};


#endif //DTP_PLOTWIDGET_H
