#include "PlotWidget.h"

#include <iostream>
#include <QPainter>
#include <QPaintEvent>

#include "MathUtil.h"


const static int TICK_SIZE = 5;

PlotWidget::PlotWidget(PlotType plot, QWidget* parent) :
    _plotType(plot), QWidget(parent){
}

void PlotWidget::paintEvent(QPaintEvent* event){
    barPlot2();
    QWidget::paintEvent(event);
}

void PlotWidget::addDataSeries(AxisType axis, const std::vector<std::string>& labels, const DataSeriesPtr& series){
    switch (axis) {
        case AxisType::X:
            _xDataSeries.push_back(series);
            _xLabels.push_back(labels);
            break;
        case AxisType::Y:
            _yDataSeries.push_back(series);
            _yLabels.push_back(labels);
            break;
    }
}


void PlotWidget::barPlot2(){
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int plotWidth = rect().width();
    int plotHeight = rect().height();
    // Background
    painter.fillRect(rect(), QColor(224, 236, 255));

    // establish size of values to label on y axis - this determines position of y axis
    SeriesSummaryPtr ySummary = _xDataSeries[0]->summary();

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
    drawBars(painter, ppu, _xDataSeries[0], xAxisLine);
}

void PlotWidget::drawBars(QPainter& painter, double ppu, const DataSeriesPtr& values, const QLineF& xLine){
    int bars = values->size();

    int margin = 10;
    double width = xLine.length();
    double barStart = ((width - margin) / bars);
    double barWidth = barStart - 10;
    painter.setBrush(Qt::blue);

    auto labels = _xLabels[0];

    if (auto intSeries = std::dynamic_pointer_cast<DataSeries<int>>(values)) {
        // Draw Bars
        for (int i = 0; i < bars; ++i) {
            double barHeight = ((*intSeries)[i] * ppu);
            double x = xLine.x1() + margin + (i * barStart);
            double y = xLine.y1() - barHeight;
            painter.drawRect(x, y, barWidth, barHeight);

            drawBarPlotLabel(painter, x , xLine.y1(), barWidth, labels[i]);
        }

    } else if (auto dblSeries = std::dynamic_pointer_cast<DataSeries<double>>(values)) {
        // Draw Bars
        for (int i = 0; i < bars; ++i) {
            double barHeight = ((*dblSeries)[i] * ppu);
            double x = xLine.x1() + margin + (i * barStart);
            double y = xLine.y1() - barHeight;
            painter.drawRect(x, y, barWidth, barHeight);

            drawBarPlotLabel(painter, x , xLine.y1(), barWidth, labels[i]);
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
void PlotWidget::drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label){
    QString text = QString::fromStdString(label);
    double textWidth = painter.fontMetrics().horizontalAdvance(text);
    double middleBar = barX + (barWidth / 2) - (textWidth / 2);
    painter.drawText(middleBar, barY + 14, text);
}

/**
 * Used to determine the number of digits to display on an axis
 * @param n
 * @return roughly analogous to log10 of n
 */
int PlotWidget::axisDigits(double n){
    return static_cast<int>(std::abs(std::floor(std::log10(n)))) + 1;
}

void PlotWidget::scatterPlot(){
    // QPainter painter(this);
    // painter.setRenderHint(QPainter::Antialiasing);
    // int plotWidth = rect().width();
    // int plotHeight = rect().height();
    // // Background
    // painter.fillRect(rect(), QColor(224, 236, 255));
    //
    // // Y axis on left
    // QLineF yAxisLine(_plotMargin, _plotMargin, _plotMargin, plotHeight - _plotMargin);
    // painter.drawLine(yAxisLine);
    // SeriesSummaryPtr ySummary = _yDataSeries[0]->summary();
    // std::vector<int> yTicks = generateTicks(yAxisLine);
    // drawTicks(painter, 1.2, yAxisLine, yTicks);
    //
    // // X axis on bottom
    // QLine xAxisLine(_plotMargin, plotHeight - _plotMargin, plotWidth - _plotMargin, plotHeight - _plotMargin);
    // painter.drawLine(xAxisLine);
    // SeriesSummaryPtr xSummary = _xDataSeries[0]->summary();
}

void PlotWidget::drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces,
                                   int digits, const QLineF& line, const std::vector<int>& ticks){
    painter.setPen(QColor(100, 100, 100));
    double startY = line.p2().y();
    double x = line.p2().x();

    for (size_t i = 0; i < ticks.size(); ++i) {
        int tick = ticks[i];
        painter.drawLine(x, startY - tick, x - TICK_SIZE, startY - tick);
        painter.drawText(x - 10 - (digits * 8), startY - tick + 4, QString::number(tickValues[i], 'f', decimalPlaces));
    }
}

void PlotWidget::barPlot(){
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
}
