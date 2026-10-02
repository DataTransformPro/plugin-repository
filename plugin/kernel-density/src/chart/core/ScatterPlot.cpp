#include "ScatterPlot.h"

namespace plg::kde {

static constexpr int SCATTER_POINT_RADIUS = 4;

ScatterPlot::ScatterPlot(QWidget* parent) : DualAxisPlot(parent) {
    _xAxis.setIncludeZeroBaseline(false);
    _yAxis.setIncludeZeroBaseline(false);
}

void ScatterPlot::paintEvent(QPaintEvent* event) {
    try {
        if (!_xData || !_yData || _xData->size() == 0 || _yData->size() == 0) {
            QWidget::paintEvent(event);
            return;
        }

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QLineF xAxisLine = layoutBothAxes(painter);

        painter.setBrush(_brushColor);
        int points = static_cast<int>(_xData->size());
        for (int i = 0; i < points; ++i) {
            double x = xAxisLine.x1() + _xAxis.toPixelOffset(_xData->valueAt(i));
            double y = xAxisLine.y1() - _yAxis.toPixelOffset(_yData->valueAt(i));
            painter.drawEllipse(QPointF(x, y), SCATTER_POINT_RADIUS, SCATTER_POINT_RADIUS);
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_CHART) << "ScatterPlot::paintEvent: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_CHART) << "ScatterPlot::paintEvent: unknown exception";
    }
    QWidget::paintEvent(event);
}
}  // namespace plg::kde
