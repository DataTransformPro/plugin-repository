#include "CurvedLinePlot.h"

#include <QPainterPath>
#include <algorithm>
#include <stdexcept>

static constexpr double CURVE_LINE_WIDTH = 2.0;
static constexpr Qt::GlobalColor CURVE_LINE_COLOUR = Qt::blue;

CurvedLinePlot::CurvedLinePlot(QWidget* parent) : Plot(parent) {
}

void CurvedLinePlot::addDataSeries(AxisType axis, const DataSeriesPtr& series) {
    switch (axis) {
        case AxisType::X:
            if (_yData && _yData->size() != series->size()) {
                throw std::invalid_argument("CurvedLinePlot: x and y data series must be the same size. x: " +
                                            std::to_string(series->size()) + " y: " + std::to_string(_yData->size()));
            }
            _xData = series;
            break;
        case AxisType::Y:
            if (_xData && _xData->size() != series->size()) {
                throw std::invalid_argument("CurvedLinePlot: x and y data series must be the same size. x: " +
                                            std::to_string(_xData->size()) + " y: " + std::to_string(series->size()));
            }
            _yData = series;
            break;
    }
}

void CurvedLinePlot::clear() {
    _xData.reset();
    _yData.reset();
    update();
}

void CurvedLinePlot::paintEvent(QPaintEvent* event) {
    if (!_xData || !_yData) {
        QWidget::paintEvent(event);
        return;
    }

    QPainter painter(this);

    painter.fillRect(rect(), QColor(192, 232, 167));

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

    drawCurve(painter, xAxisLine);

    QWidget::paintEvent(event);
}

void CurvedLinePlot::drawCurve(QPainter& painter, const QLineF& xLine) const {
    int points = static_cast<int>(_xData->size());
    if (points == 0) {
        return;
    }

    std::vector<QPointF> plotPoints;
    plotPoints.reserve(points);
    for (int i = 0; i < points; ++i) {
        double x = xLine.x1() + _xAxis.toPixelOffset(_xData->valueAt(i));
        double y = xLine.y1() - _yAxis.toPixelOffset(_yData->valueAt(i));
        plotPoints.emplace_back(x, y);
    }

    QPainterPath path;
    path.moveTo(plotPoints[0]);

    if (points == 1) {
        painter.setPen(QPen(CURVE_LINE_COLOUR, CURVE_LINE_WIDTH));
        painter.drawPath(path);
        return;
    }

    // smooth the point-to-point line into a continuous curve by turning each
    // segment into a cubic bezier, using the neighbouring points (Catmull-Rom
    // style, clamped to the end points) to derive the control points so the
    // curve passes through every data point
    for (int i = 0; i < points - 1; ++i) {
        const QPointF& p0 = plotPoints[std::max(i - 1, 0)];
        const QPointF& p1 = plotPoints[i];
        const QPointF& p2 = plotPoints[i + 1];
        const QPointF& p3 = plotPoints[std::min(i + 2, points - 1)];

        QPointF ctrl1 = p1 + (p2 - p0) / 6.0;
        QPointF ctrl2 = p2 - (p3 - p1) / 6.0;
        path.cubicTo(ctrl1, ctrl2, p2);
    }

    painter.setPen(QPen(CURVE_LINE_COLOUR, CURVE_LINE_WIDTH));
    painter.drawPath(path);
}
