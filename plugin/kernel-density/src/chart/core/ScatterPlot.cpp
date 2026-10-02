#include "ScatterPlot.h"

#include <stdexcept>

namespace plg::kde {

static constexpr int SCATTER_POINT_RADIUS = 4;

ScatterPlot::ScatterPlot(QWidget* parent) : Plot(parent) {
    _xAxis.setIncludeZeroBaseline(false);
    _yAxis.setIncludeZeroBaseline(false);
}

void ScatterPlot::addDataSeries(AxisType axis, const DataSeriesPtr& series) {
    switch (axis) {
        case AxisType::X:
            if (_yData && _yData->size() != series->size()) {
                throw std::invalid_argument("ScatterPlot: x and y data series must be the same size");
            }
            _xData = series;
            break;
        case AxisType::Y:
            if (_xData && _xData->size() != series->size()) {
                throw std::invalid_argument("ScatterPlot: x and y data series must be the same size");
            }
            _yData = series;
            break;
    }
}

void ScatterPlot::clear() {
    _xData.reset();
    _yData.reset();
    update();
}

void ScatterPlot::paintEvent(QPaintEvent* event) {
    if (!_xData || !_yData || _xData->size() == 0 || _yData->size() == 0) {
        QWidget::paintEvent(event);
        return;
    }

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
    digits = axisDigits(xSummary->max);
    std::vector<int> xTicks = _xAxis.ticks();
    std::vector<double> xTickValues = _xAxis.tickValues();
    drawHorizontalTicks(painter, xTickValues, _xAxis.tickDecimalPlaces(), digits, xAxisLine, xTicks);

    painter.setBrush(_brushColor);
    int points = static_cast<int>(_xData->size());
    for (int i = 0; i < points; ++i) {
        double x = xAxisLine.x1() + _xAxis.toPixelOffset(_xData->valueAt(i));
        double y = xAxisLine.y1() - _yAxis.toPixelOffset(_yData->valueAt(i));
        painter.drawEllipse(QPointF(x, y), SCATTER_POINT_RADIUS, SCATTER_POINT_RADIUS);
    }
    QWidget::paintEvent(event);
}
}  // namespace plg::kde
