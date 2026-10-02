#include "CurvedLinePlot.h"

#include <QPainterPath>
#include <algorithm>
#include <cmath>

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

CurvedLinePlot::CurvedLinePlot(QWidget* parent) : DualAxisPlot(parent) {
    _xAxis.setIncludeZeroBaseline(false);
    _yAxis.setIncludeZeroBaseline(false);
}

void CurvedLinePlot::setData(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries) {
    requireSameSize(xSeries, ySeries);
    _xData = xSeries;
    _yData = ySeries;
    update();
}

void CurvedLinePlot::paintEvent(QPaintEvent* event) {
    try {
        if (!_xData || !_yData || _xData->size() == 0 || _yData->size() == 0) {
            QWidget::paintEvent(event);
            return;
        }

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QLineF xAxisLine = layoutBothAxes(painter);

        drawCurve(painter, xAxisLine);

    } catch (const std::exception& e) {
        qCCritical(LC_KDE_CHART) << "CurvedLinePlot::paintEvent: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_CHART) << "CurvedLinePlot::paintEvent: unknown exception";
    }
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
