#include "BarPlot.h"

static constexpr int BAR_GAP = 20;
static constexpr int BAR_PLOT_LEFT_MARGIN = 10;
static constexpr int BAR_PLOT_X_LABEL_GAP = 15;

BarPlot::BarPlot(QWidget* parent): Plot(parent) {

}
void BarPlot::addDataSeries(const std::vector<std::string>& labels, const DataSeriesPtr& series) {
    _labels = labels;
    _data = series;
}


void BarPlot::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int plotWidth = rect().width();
    int plotHeight = rect().height();

    // establish size of values to label on y axis - this determines position of y
    // axis
    SeriesSummaryPtr ySummary = _data->summary();

    int digits = axisDigits(ySummary->max);

    // Y axis on left - is actually values
    int left = _plotMargin.left() + digits * 5;
    QLineF yAxisLine(left, _plotMargin.top(), left, plotHeight - _plotMargin.bottom());

    _yAxis.setLine(&yAxisLine);
    _yAxis.setSummary(ySummary);
    painter.drawLine(yAxisLine);
    std::vector<int> yTicks = _yAxis.ticks();
    std::vector<double> yTickValues = _yAxis.tickValues();

    drawVerticalTicks(painter, yTickValues, _yAxis.tickDecimalPlaces(), digits, yAxisLine, yTicks);

    // X axis on bottom - labels
    int bottomY = plotHeight - _plotMargin.bottom();
    QLineF xAxisLine(left, bottomY, plotWidth - _plotMargin.right(), bottomY);
    _xAxis.setLine(&xAxisLine);
    painter.drawLine(xAxisLine);
    double ppu = _yAxis.pixelsPerUnit();
    drawBars(painter, ppu, xAxisLine);

    QWidget::paintEvent(event);
}

void BarPlot::drawBars(QPainter& painter, double ppu, const QLineF& xLine) const {
    int bars = _data->size();

    double margin = BAR_PLOT_LEFT_MARGIN;
    double barStart = (xLine.length() - margin) / bars;
    double barWidth = barStart - BAR_GAP;
    painter.setBrush(Qt::blue);


    auto drawBar = [&](double value, int i) {
        double barHeight = value * ppu;
        double x = xLine.x1() + margin + (i * barStart);
        double y = xLine.y1() - barHeight;
        painter.drawRect(x, y, barWidth, barHeight);
        drawBarPlotLabel(painter, x, xLine.y1(), barWidth, _labels[i]);
    };

    if (auto intSeries = std::dynamic_pointer_cast<DataSeries<int>>(_data)) {
        for (int i = 0; i < bars; ++i) {
            drawBar((*intSeries)[i], i);
        }
    } else if (auto dblSeries = std::dynamic_pointer_cast<DataSeries<double>>(_data)) {
        for (int i = 0; i < bars; ++i) {
            drawBar((*dblSeries)[i], i);
        }
    }
}

/**
 *
 * @param painter Align text underneath bar plot
 * @param barX
 * @param barY
 * @param barWidth
 * @param label
 */
void BarPlot::drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label) const {
    QString text = QString::fromStdString(label);
    double textWidth = painter.fontMetrics().horizontalAdvance(text);
    double middleBar = barX + (barWidth / 2) - (textWidth / 2);
    painter.drawText(middleBar, barY + BAR_PLOT_X_LABEL_GAP, text);
}


