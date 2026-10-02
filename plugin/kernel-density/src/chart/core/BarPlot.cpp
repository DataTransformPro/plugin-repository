#include "BarPlot.h"

#include <algorithm>
#include <stdexcept>

namespace plg::kde {

static constexpr int BAR_GAP = 20;
static constexpr int BAR_PLOT_LEFT_MARGIN = 10;
static constexpr int BAR_PLOT_X_LABEL_GAP = 15;
static constexpr double BAR_MIN_WIDTH = 1.0;

BarPlot::BarPlot(QWidget* parent) : Plot(parent) {
}

void BarPlot::addDataSeries(const std::vector<std::string>& labels, const DataSeriesPtr& series) {
    if (labels.size() != series->size()) {
        throw std::invalid_argument("BarPlot: labels and data series must be the same size");
    }
    _labels = labels;
    _data = series;
}

void BarPlot::clear() {
    _data.reset();
    _labels.clear();
    update();
}

void BarPlot::paintEvent(QPaintEvent* event) {
    try {
        if (!_data || _data->size() == 0) {
            QWidget::paintEvent(event);
            return;
        }

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        int plotWidth = rect().width();
        int plotHeight = rect().height();

        // establish size of values to label on y axis - this determines position of y
        // axis
        SeriesSummaryPtr ySummary = _data->summary();

        int digits = axisDigits(ySummary->min, ySummary->max);

        // Y axis on left - is actually values
        int left = _plotMargin.left() + digits * Y_AXIS_MARGIN_PER_DIGIT;
        painter.setPen(QPen(_axisColor));
        QLineF yAxisLine(left, _plotMargin.top(), left, plotHeight - _plotMargin.bottom());

        _yAxis.setLine(yAxisLine);
        _yAxis.setSummary(ySummary);
        painter.drawLine(yAxisLine);
        std::vector<int> yTicks = _yAxis.ticks();
        std::vector<double> yTickValues = _yAxis.tickValues();

        drawVerticalTicks(painter, yTickValues, _yAxis.tickDecimalPlaces(), digits, yAxisLine, yTicks);

        // X axis on bottom - labels
        int bottomY = plotHeight - _plotMargin.bottom();
        QLineF xAxisLine(left, bottomY, plotWidth - _plotMargin.right(), bottomY);
        painter.drawLine(xAxisLine);
        drawBars(painter, xAxisLine);

    } catch (const std::exception& e) {
        qCCritical(LC_KDE_CHART) << "BarPlot::paintEvent: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_CHART) << "BarPlot::paintEvent: unknown exception";
    }
    QWidget::paintEvent(event);
}

void BarPlot::drawBars(QPainter& painter, const QLineF& xLine) const {
    int bars = static_cast<int>(_data->size());
    if (bars == 0) {
        return;
    }

    double margin = BAR_PLOT_LEFT_MARGIN;
    double barStart = (xLine.length() - margin) / bars;
    double barWidth = std::max(BAR_MIN_WIDTH, barStart - BAR_GAP);
    painter.setBrush(_brushColor);

    for (int i = 0; i < bars; ++i) {
        double barHeight = _yAxis.toPixelOffset(_data->valueAt(i));
        double x = xLine.x1() + margin + (i * barStart);
        double y = xLine.y1() - barHeight;
        painter.drawRect(x, y, barWidth, barHeight);
        drawBarPlotLabel(painter, x, xLine.y1(), barWidth, _labels[i]);
    }
}

void BarPlot::drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label) const {
    QString text = QString::fromStdString(label);
    double textWidth = painter.fontMetrics().horizontalAdvance(text);
    double middleBar = barX + (barWidth / 2) - (textWidth / 2);
    painter.drawText(middleBar, barY + BAR_PLOT_X_LABEL_GAP, text);
}
}  // namespace plg::kde
