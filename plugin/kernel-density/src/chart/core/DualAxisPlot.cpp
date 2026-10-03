#include "DualAxisPlot.h"

#include <stdexcept>
#include <string>

namespace plg::kde {

DualAxisPlot::DualAxisPlot(QWidget* parent) : Plot(parent) {
}

void DualAxisPlot::addDataSeries(AxisType axis, const DataSeriesPtr& series) {
    switch (axis) {
        case AxisType::X:
            requireSameSize(series, _yData);
            _xData = series;
            break;
        case AxisType::Y:
            requireSameSize(_xData, series);
            _yData = series;
            break;
    }
    update();
}

void DualAxisPlot::setSeries(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries) {
    requireSameSize(xSeries, ySeries);
    _xData = xSeries;
    _yData = ySeries;
    update();
}

void DualAxisPlot::setIncludeZeroBaseline(bool includeZeroBaseline) {
    _xAxis.setIncludeZeroBaseline(includeZeroBaseline);
    _yAxis.setIncludeZeroBaseline(includeZeroBaseline);
}

void DualAxisPlot::clear() {
    _xData.reset();
    _yData.reset();
    update();
}

void DualAxisPlot::requireSameSize(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries) {
    if (!xSeries || !ySeries || xSeries->size() == ySeries->size()) {
        return;
    }
    throw std::invalid_argument("x and y data series must be the same size. x: " + std::to_string(xSeries->size()) +
                                " y: " + std::to_string(ySeries->size()));
}

QLineF DualAxisPlot::layoutBothAxes(QPainter& painter) {
    const SeriesSummaryPtr xSummary = _xData->summary();
    const SeriesSummaryPtr ySummary = _yData->summary();
    const int plotWidth = rect().width();
    const int plotHeight = rect().height();

    const QLineF yAxisLine = layoutYAxis(painter, _yAxis, ySummary);
    const double left = yAxisLine.x1();

    // X axis on bottom
    const int bottomY = plotHeight - _plotMargin.bottom();
    QLineF xAxisLine(left, bottomY, plotWidth - _plotMargin.right(), bottomY);
    painter.drawLine(xAxisLine);
    _xAxis.setLine(xAxisLine);
    _xAxis.setSummary(xSummary);
    const int digits = axisDigits(xSummary->min, xSummary->max);
    const std::vector<int> xTicks = _xAxis.ticks();
    drawHorizontalTicks(painter, _xAxis.tickValues(), _xAxis.tickDecimalPlaces(), digits, xAxisLine, xTicks);

    return xAxisLine;
}
}  // namespace plg::kde
