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
    if (series == nullptr) {
        throw std::invalid_argument("BarPlot: data series cannot be null");
    }
    if (labels.size() != series->size()) {
        throw std::invalid_argument("BarPlot: labels and data series must be the same size");
    }
    _labels = labels;
    _data = series;
    update();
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

        // the size of the values labelled on the y axis determines its position
        const QLineF yAxisLine = layoutYAxis(painter, _yAxis, _data->summary());
        const double left = yAxisLine.x1();

        // X axis on bottom - labels
        int bottomY = plotHeight - plotMargin().bottom();
        QLineF xAxisLine(left, bottomY, plotWidth - plotMargin().right(), bottomY);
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
    // the series is shared and may have grown since addDataSeries() checked it against the labels
    int bars = static_cast<int>((std::min)(_data->size(), _labels.size()));
    if (bars == 0) {
        return;
    }

    double margin = BAR_PLOT_LEFT_MARGIN;
    double barStart = (xLine.length() - margin) / bars;
    double barWidth = (std::max)(BAR_MIN_WIDTH, barStart - BAR_GAP);
    painter.setBrush(brushColor());

    // bars grow from the value-0 row, not the axis baseline - with negative
    // data the baseline is the series minimum, so negatives extend downward
    const double zeroY = xLine.y1() - _yAxis.toPixelOffset(0.0);
    for (int i = 0; i < bars; ++i) {
        double valueY = xLine.y1() - _yAxis.toPixelOffset(_data->valueAt(i));
        double x = xLine.x1() + margin + (i * barStart);
        painter.drawRect(QRectF(QPointF(x, valueY), QPointF(x + barWidth, zeroY)).normalized());
        drawBarPlotLabel(painter, x, xLine.y1(), barWidth, _labels[i]);
    }
}

void BarPlot::drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label) const {
    QString text = QString::fromStdString(label);
    double textWidth = painter.fontMetrics().horizontalAdvance(text);
    double middleBar = barX + (barWidth / 2) - (textWidth / 2);
    painter.drawText(QPointF(middleBar, barY + BAR_PLOT_X_LABEL_GAP), text);
}
}  // namespace plg::kde
