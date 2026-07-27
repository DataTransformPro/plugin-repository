#include "ScatterPlot.h"

static constexpr int SCATTER_POINT_RADIUS = 4;

static constexpr Qt::GlobalColor SCATTER_POINT_COLOUR = Qt::blue;

ScatterPlot::ScatterPlot(QWidget* parent) : Plot(parent) {}

void ScatterPlot::addDataSeries(AxisType axis, const DataSeriesPtr& series) {
    switch (axis) {
        case AxisType::X:
            _xData = series;
            break;
        case AxisType::Y:
            _yData = series;
            break;
    }
}

void ScatterPlot::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int plotWidth = rect().width();
    int plotHeight = rect().height();

    SeriesSummaryPtr ySummary = _yData->summary();

    int digits = axisDigits(ySummary->max);

    // Y axis on left - is actually values
    int left = _plotMargin.left() + digits * 5;

    // Y axis on left
    QLineF yAxisLine(left, _plotMargin.top(), left, plotHeight - _plotMargin.bottom());

    _yAxis.setLine(&yAxisLine);
    _yAxis.setSummary(ySummary);
    painter.drawLine(yAxisLine);
    std::vector<int> yTicks = _yAxis.ticks();
    std::vector<double> yTickValues = _yAxis.tickValues();

    drawVerticalTicks(painter, yTickValues, _yAxis.tickDecimalPlaces(), digits, yAxisLine, yTicks);

    // X axis on bottom
    int bottomY = plotHeight - _plotMargin.bottom();
    QLineF xAxisLine(left, bottomY, plotWidth - _plotMargin.right(), bottomY);
    painter.drawLine(xAxisLine);
    SeriesSummaryPtr xSummary = _xData->summary();
    _xAxis.setLine(&xAxisLine);
    _xAxis.setSummary(xSummary);
    double xPPU = _xAxis.pixelsPerUnit();
    digits = axisDigits(xSummary->max);
    std::vector<int> xTicks = _xAxis.ticks();
    std::vector<double> xTickValues = _xAxis.tickValues();
    drawHorizontalTicks(painter, xTickValues, _xAxis.tickDecimalPlaces(), digits, xAxisLine, xTicks);

    double yPPU = _yAxis.pixelsPerUnit();
    auto valueAt = [](const DataSeriesPtr& series, int i) -> double {
        if (auto intSeries = std::dynamic_pointer_cast<DataSeries<int>>(series)) {
            return (*intSeries)[i];
        }
        if (auto dblSeries = std::dynamic_pointer_cast<DataSeries<double>>(series)) {
            return (*dblSeries)[i];
        }
        return 0.0;
    };

    painter.setBrush(SCATTER_POINT_COLOUR);
    int points = static_cast<int>(_xData->size());
    for (int i = 0; i < points; ++i) {
        double x = xAxisLine.x1() + valueAt(_xData, i) * xPPU;
        double y = xAxisLine.y1() - valueAt(_yData, i) * yPPU;
        painter.drawEllipse(QPointF(x, y), SCATTER_POINT_RADIUS, SCATTER_POINT_RADIUS);
    }
    QWidget::paintEvent(event);
}