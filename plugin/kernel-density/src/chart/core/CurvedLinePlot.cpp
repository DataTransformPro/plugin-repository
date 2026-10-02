#include "CurvedLinePlot.h"

#include <QPainterPath>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace plg::kde {

static constexpr double CURVE_LINE_WIDTH = 2.0;

namespace {
// per-point dy/dx tangent for a Fritsch-Carlson monotone cubic Hermite spline
// through pixel-space points (assumed in ascending x order). Unlike a uniform
// Catmull-Rom spline - which derives tangents from neighbouring point indices
// rather than actual x-distance - this can't overshoot past a neighbouring
// data point or bend backward in x when points are unevenly spaced.
std::vector<double> monotoneTangents(const std::vector<QPointF>& points) {
    int n = static_cast<int>(points.size());
    std::vector<double> secants(n - 1);
    for (int i = 0; i < n - 1; ++i) {
        double dx = points[i + 1].x() - points[i].x();
        secants[i] = dx == 0.0 ? 0.0 : (points[i + 1].y() - points[i].y()) / dx;
    }

    std::vector<double> tangents(n);
    tangents[0] = secants[0];
    tangents[n - 1] = secants[n - 2];
    for (int i = 1; i < n - 1; ++i) {
        tangents[i] = (secants[i - 1] + secants[i]) / 2.0;
    }

    // clamp each pair of tangents against its own secant so the spline never
    // overshoots the data point it's approaching
    for (int i = 0; i < n - 1; ++i) {
        if (secants[i] == 0.0) {
            tangents[i] = 0.0;
            tangents[i + 1] = 0.0;
            continue;
        }
        double alpha = tangents[i] / secants[i];
        double beta = tangents[i + 1] / secants[i];
        if (alpha < 0.0) {
            tangents[i] = 0.0;
            alpha = 0.0;
        }
        if (beta < 0.0) {
            tangents[i + 1] = 0.0;
            beta = 0.0;
        }
        double magnitude = alpha * alpha + beta * beta;
        if (magnitude > 9.0) {
            double tau = 3.0 / std::sqrt(magnitude);
            tangents[i] = tau * alpha * secants[i];
            tangents[i + 1] = tau * beta * secants[i];
        }
    }
    return tangents;
}
}  // namespace

CurvedLinePlot::CurvedLinePlot(QWidget* parent) : Plot(parent) {
    _xAxis.setIncludeZeroBaseline(false);
    _yAxis.setIncludeZeroBaseline(false);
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

void CurvedLinePlot::setData(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries) {
    if (xSeries->size() != ySeries->size()) {
        throw std::invalid_argument("CurvedLinePlot: x and y data series must be the same size. x: " + std::to_string(xSeries->size()) +
                                    " y: " + std::to_string(ySeries->size()));
    }
    _xData = xSeries;
    _yData = ySeries;
    update();
}

void CurvedLinePlot::clear() {
    _yData.reset();
    _xData.reset();
    update();
}

void CurvedLinePlot::paintEvent(QPaintEvent* event) {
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
    const int left = _plotMargin.left() + digits * 5;

    painter.setPen(QPen(_axisColor));
    // Y axis on left
    QLineF yAxisLine(left, _plotMargin.top(), left, plotHeight - _plotMargin.bottom());

    _yAxis.setLine(yAxisLine);
    _yAxis.setSummary(ySummary);
    painter.drawLine(yAxisLine);
    std::vector<int> yTicks = _yAxis.ticks();
    std::vector<double> yTickValues = _yAxis.tickValues();

    drawVerticalTicks(painter, yTickValues, _yAxis.tickDecimalPlaces(), digits, yAxisLine, yTicks);

    // X axis on bottom
    int bottomY = plotHeight - _plotMargin.bottom();
    QLineF xAxisLine(left, bottomY, plotWidth - _plotMargin.right(), bottomY);
    painter.drawLine(xAxisLine);
    const SeriesSummaryPtr xSummary = _xData->summary();
    _xAxis.setLine(xAxisLine);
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
        painter.setPen(QPen(_penColor, CURVE_LINE_WIDTH));
        painter.drawPath(path);
        return;
    }

    // smooth the point-to-point line into a continuous curve by turning each
    // segment into a cubic bezier equivalent to a monotone Hermite spline
    // (see monotoneTangents), so the curve passes through every data point
    // without overshooting past its neighbours
    std::vector<double> tangents = monotoneTangents(plotPoints);
    for (int i = 0; i < points - 1; ++i) {
        double h = plotPoints[i + 1].x() - plotPoints[i].x();
        QPointF ctrl1 = plotPoints[i] + QPointF(h, tangents[i] * h) / 3.0;
        QPointF ctrl2 = plotPoints[i + 1] - QPointF(h, tangents[i + 1] * h) / 3.0;
        path.cubicTo(ctrl1, ctrl2, plotPoints[i + 1]);
    }

    painter.setPen(QPen(_penColor, CURVE_LINE_WIDTH));
    painter.drawPath(path);
}
}  // namespace plg::kde
