#include "Plot.h"

#include <QPaintEvent>
#include <QPainter>
#include <iostream>

#include "MathUtil.h"

namespace plg::kde {

static constexpr int TICK_SIZE = 5;
static constexpr int LABEL_GAP = 15;

Plot::Plot(QWidget* parent) : QWidget(parent) {
}

void Plot::setPen(const QColor& penColor) {
    _penColor = penColor;
}

void Plot::setBrush(const QColor& penColor) {
    _brushColor = penColor;
}

void Plot::setAxisPen(const QColor& penColor) {
    _axisColor = penColor;
}

void Plot::drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                             const std::vector<int>& ticks) const {
    painter.setPen(_axisColor);
    double startY = line.p2().y();
    double x = line.p2().x();

    for (size_t i = 0; i < ticks.size(); ++i) {
        int tick = ticks[i];
        painter.drawLine(x, startY - tick, x - TICK_SIZE, startY - tick);
        painter.drawText(x - 10 - (digits * 8), startY - tick + 4, QString::number(tickValues[i], 'f', decimalPlaces));
    }
}

void Plot::drawHorizontalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                               const std::vector<int>& ticks) const {
    painter.setPen(_axisColor);
    double startX = line.p1().x();
    double y = line.p1().y();

    for (size_t i = 0; i < ticks.size(); ++i) {
        int tick = ticks[i];
        double x = startX + tick;
        painter.drawLine(x, y, x, y + TICK_SIZE);
        painter.drawText(x - (digits * 4), y + TICK_SIZE + LABEL_GAP, QString::number(tickValues[i], 'f', decimalPlaces));
    }
}

int Plot::axisDigits(double n) {
    double magnitude = std::abs(n);
    if (magnitude == 0.0) {
        return 1;
    }
    return static_cast<int>(std::abs(std::floor(std::log10(magnitude)))) + 1;
}
}  // namespace plg::kde
