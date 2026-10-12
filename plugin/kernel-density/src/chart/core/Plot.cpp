#include "Plot.h"

#include <QPaintEvent>
#include <QPainter>
#include <cmath>

#include "MathUtil.h"

namespace plg::kde {

Q_LOGGING_CATEGORY(LC_KDE_CHART, "plugin.kde.chart")

static constexpr int TICK_SIZE = 5;
static constexpr int LABEL_GAP = 15;
// vertical-axis labels sit left of the tick, right-aligned by approximate digit width
static constexpr int Y_LABEL_GAP = 10;
static constexpr int Y_LABEL_DIGIT_WIDTH = 8;
// shifts label baseline down so text is vertically centred on the tick
static constexpr int Y_LABEL_BASELINE_OFFSET = 4;
// horizontal-axis labels are centred on the tick using half the approximate digit width
static constexpr int X_LABEL_DIGIT_HALF_WIDTH = 4;

Plot::Plot(QWidget* parent) : QWidget(parent) {
}

void Plot::setPen(const QColor& penColor) {
    _penColor = penColor;
    update();
}

void Plot::setBrush(const QColor& brushColor) {
    _brushColor = brushColor;
    update();
}

void Plot::setAxisPen(const QColor& penColor) {
    _axisColor = penColor;
    update();
}

QLineF Plot::layoutYAxis(QPainter& painter, Axis& yAxis, const SeriesSummary& ySummary) const {
    const int plotHeight = rect().height();
    const int digits = axisDigits(ySummary.min, ySummary.max);

    // Y axis on left - is actually values
    const int left = _plotMargin.left() + digits * Y_AXIS_MARGIN_PER_DIGIT;

    painter.setPen(QPen(_axisColor));
    QLineF yAxisLine(left, _plotMargin.top(), left, plotHeight - _plotMargin.bottom());
    yAxis.setLine(yAxisLine);
    yAxis.setSummary(ySummary);
    painter.drawLine(yAxisLine);
    const std::vector<int> yTicks = yAxis.ticks();
    drawVerticalTicks(painter, yAxis.tickValues(), yAxis.tickDecimalPlaces(), digits, yAxisLine, yTicks);
    return yAxisLine;
}

void Plot::drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                             const std::vector<int>& ticks) const {
    painter.setPen(_axisColor);
    double startY = line.p2().y();
    double x = line.p2().x();

    for (size_t i = 0; i < ticks.size(); ++i) {
        int tick = ticks[i];
        painter.drawLine(QLineF(x, startY - tick, x - TICK_SIZE, startY - tick));
        painter.drawText(QPointF(x - Y_LABEL_GAP - (digits * Y_LABEL_DIGIT_WIDTH), startY - tick + Y_LABEL_BASELINE_OFFSET),
                         QString::number(tickValues[i], 'f', decimalPlaces));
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
        painter.drawLine(QLineF(x, y, x, y + TICK_SIZE));
        painter.drawText(QPointF(x - (digits * X_LABEL_DIGIT_HALF_WIDTH), y + TICK_SIZE + LABEL_GAP),
                         QString::number(tickValues[i], 'f', decimalPlaces));
    }
}

int Plot::axisDigits(double n) {
    double magnitude = std::abs(n);
    if (magnitude == 0.0) {
        return 1;
    }
    return static_cast<int>(std::abs(std::floor(std::log10(magnitude)))) + 1;
}

int Plot::axisDigits(double min, double max) {
    const int digits = axisDigits((std::max)(std::abs(min), std::abs(max)));
    return min < 0.0 ? digits + 1 : digits;
}
}  // namespace plg::kde
