#include "PlotWidget.h"
#include <QPainter>
#include <QPaintEvent>

void PlotWidget::paintEvent(QPaintEvent* event){
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Background
    painter.fillRect(rect(), QColor(172, 203, 252));

    // Chart Data (Example: simple bar heights)
    QVector<int> values = {30, 70, 45, 90, 20};
    int margin = 30;
    int width = rect().width();
    int height = rect().height();
    int barWidth = (width - (2 * margin)) / values.size();

    // Draw Axis
    painter.drawLine(margin, height - margin, width - margin, height - margin);
    painter.drawLine(margin, margin, margin, height - margin);

    // Draw Bars
    painter.setBrush(Qt::blue);
    for (int i = 0; i < values.size(); ++i) {
        int barHeight = static_cast<double>(values[i]) / 100 * (height - 2 * margin);
        int x = margin + (i * barWidth);
        int y = height - margin - barHeight;

        painter.drawRect(x + 5, y, barWidth - 10, barHeight);
    }
    QWidget::paintEvent(event);
}
