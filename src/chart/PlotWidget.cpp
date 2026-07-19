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

    // Y axis on left - is actually values
    QLineF yAxisLine(_plotMargin.left(), _plotMargin.top(), _plotMargin.left(), plotHeight - _plotMargin.bottom());

    _yAxis.setLine(&yAxisLine);
    _yAxis.setSummary(_xDataSeries[0]->summary());
    painter.drawLine(yAxisLine);
    std::vector<int> yTicks = _yAxis.ticks();

    // pixels per unit value
    SeriesSummaryPtr ySummary = _xDataSeries[0]->summary();
    double pixelsPerValue = plotHeight/ ySummary->max;
    int tickName = static_cast<int>(dtp::roundUpToPowerOf10(ySummary->max / 10.0));
    drawTicks(painter, tickName, yAxisLine, yTicks);

    // X axis on bottom - labels
    QLine xAxisLine(_plotMargin.left(), plotHeight - _plotMargin.bottom(), plotWidth - _plotMargin.right(), plotHeight - _plotMargin.bottom());
    painter.drawLine(xAxisLine);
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

void PlotWidget::drawTicks(QPainter& painter, double tickName, const QLineF& line, const std::vector<int>& ticks){
    painter.setPen(QColor(100, 100, 100));
    double startY = line.p2().y();
    double x = line.p2().x();
    int i = 1;
    for (const int tick : ticks) {
        painter.drawLine(x, startY - tick, x - TICK_SIZE, startY - tick);
        painter.drawText(x - 30, startY - tick + 4, QString::number(static_cast<int>(i++ * tickName)));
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
