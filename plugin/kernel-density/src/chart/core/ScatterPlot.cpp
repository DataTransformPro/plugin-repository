#include "ScatterPlot.h"

namespace plg::kde {

static constexpr int SCATTER_POINT_RADIUS = 4;

ScatterPlot::ScatterPlot(QWidget* parent) : DualAxisPlot(parent) {
    setIncludeZeroBaseline(false);
}

void ScatterPlot::paintEvent(QPaintEvent* event) {
    try {
        if (!xData() || !yData() || xData()->size() == 0 || yData()->size() == 0) {
            QWidget::paintEvent(event);
            return;
        }

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QLineF xAxisLine = layoutBothAxes(painter);

        painter.setBrush(_brushColor);
        int points = static_cast<int>(xData()->size());
        for (int i = 0; i < points; ++i) {
            double x = xAxisLine.x1() + xAxis().toPixelOffset(xData()->valueAt(i));
            double y = xAxisLine.y1() - yAxis().toPixelOffset(yData()->valueAt(i));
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
