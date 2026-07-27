#include "PlotWidget.h"

#include <QPaintEvent>
#include <QPainter>
#include <iostream>

#include "MathUtil.h"

static constexpr int TICK_SIZE = 5;
static constexpr int BAR_GAP = 20;
static constexpr int BAR_PLOT_LEFT_MARGIN = 10;
static constexpr int BAR_PLOT_X_LABEL_GAP = 15;
static constexpr int SCATTER_POINT_RADIUS = 4;

static constexpr Qt::GlobalColor SCATTER_POINT_COLOUR = Qt::blue;

PlotWidget::PlotWidget(PlotType plot, QWidget* parent) : _plotType(plot), QWidget(parent) {}

void PlotWidget::paintEvent(QPaintEvent* event) {
    switch (_plotType) {
        case PlotType::Scatter:
            scatterPlot();
            break;
        case PlotType::Bar:
            barPlot();
            break;
        case PlotType::Line:
            break;
        case PlotType::KernelDensity:
            break;
    }

    QWidget::paintEvent(event);
}

void PlotWidget::addDataSeries(AxisType axis, const std::vector<std::string>& labels, const DataSeriesPtr& series) {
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

void PlotWidget::addDataSeries(const AxisType axis, const DataSeriesPtr& series) {
    switch (axis) {
        case AxisType::X:
            _xDataSeries.push_back(series);
            break;
        case AxisType::Y:
            _yDataSeries.push_back(series);
            break;
    }
}

void PlotWidget::barPlot() {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int plotWidth = rect().width();
    int plotHeight = rect().height();

    // establish size of values to label on y axis - this determines position of y
    // axis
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

void PlotWidget::scatterPlot() {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int plotWidth = rect().width();
    int plotHeight = rect().height();

    SeriesSummaryPtr ySummary = _yDataSeries[0]->summary();

    int digits = axisDigits(ySummary->max);

    // Y axis on left - is actually values
    int left = _plotMargin.left() + digits * 5;

    // Y axis on left
    QLineF yAxisLine(left, _plotMargin.top(), left, plotHeight - _plotMargin.bottom());

    _yAxis.setLine(&yAxisLine);
    _yAxis.setSummary(ySummary);
    painter.drawLine(yAxisLine);
    std::vector<int> yTicks = _yAxis.ticks();
    std::vector<double> yTickValues = _yAxis.tickValues();

    drawVerticalTicks(painter, yTickValues, _yAxis.tickDecimalPlaces(), digits, yAxisLine, yTicks);


    // X axis on bottom
    int bottomY = plotHeight - _plotMargin.bottom();
    QLineF xAxisLine(left, bottomY, plotWidth - _plotMargin.right(), bottomY);
    painter.drawLine(xAxisLine);
    SeriesSummaryPtr xSummary = _xDataSeries[0]->summary();
    _xAxis.setLine(&xAxisLine);
    _xAxis.setSummary(xSummary);
    double xPPU = _xAxis.pixelsPerUnit();
    digits = axisDigits(xSummary->max);
    std::vector<int> xTicks = _xAxis.ticks();
    std::vector<double> xTickValues = _xAxis.tickValues();
    drawHorizontalTicks(painter, xTickValues, _xAxis.tickDecimalPlaces(), digits, xAxisLine, xTicks);

    double yPPU = _yAxis.pixelsPerUnit();
    auto valueAt = [](const DataSeriesPtr& series, int i) -> double {
        if (auto intSeries = std::dynamic_pointer_cast<DataSeries<int>>(series)) {
            return (*intSeries)[i];
        }
        if (auto dblSeries = std::dynamic_pointer_cast<DataSeries<double>>(series)) {
            return (*dblSeries)[i];
        }
        return 0.0;
    };

    painter.setBrush(SCATTER_POINT_COLOUR);
    int points = static_cast<int>(_xDataSeries[0]->size());
    for (int i = 0; i < points; ++i) {
        double x = xAxisLine.x1() + valueAt(_xDataSeries[0], i) * xPPU;
        double y = xAxisLine.y1() - valueAt(_yDataSeries[0], i) * yPPU;
        painter.drawEllipse(QPointF(x, y), SCATTER_POINT_RADIUS, SCATTER_POINT_RADIUS);
    }
}

void PlotWidget::drawBars(QPainter& painter, double ppu, const DataSeriesPtr& values, const QLineF& xLine) const {
    int bars = values->size();

    double margin = BAR_PLOT_LEFT_MARGIN;
    double barStart = (xLine.length() - margin) / bars;
    double barWidth = barStart - BAR_GAP;
    painter.setBrush(Qt::blue);

    const auto& labels = _xLabels[0];

    auto drawBar = [&](double value, int i) {
        double barHeight = value * ppu;
        double x = xLine.x1() + margin + (i * barStart);
        double y = xLine.y1() - barHeight;
        painter.drawRect(x, y, barWidth, barHeight);
        drawBarPlotLabel(painter, x, xLine.y1(), barWidth, labels[i]);
    };

    if (auto intSeries = std::dynamic_pointer_cast<DataSeries<int>>(values)) {
        for (int i = 0; i < bars; ++i) {
            drawBar((*intSeries)[i], i);
        }
    } else if (auto dblSeries = std::dynamic_pointer_cast<DataSeries<double>>(values)) {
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
void PlotWidget::drawBarPlotLabel(QPainter& painter, double barX, double barY, double barWidth, const std::string& label) {
    QString text = QString::fromStdString(label);
    double textWidth = painter.fontMetrics().horizontalAdvance(text);
    double middleBar = barX + (barWidth / 2) - (textWidth / 2);
    painter.drawText(middleBar, barY + BAR_PLOT_X_LABEL_GAP, text);
}

/**
 * Used to determine the number of digits to display on an axis
 * @param n
 * @return roughly analogous to log10 of n
 */
int PlotWidget::axisDigits(double n) { return static_cast<int>(std::abs(std::floor(std::log10(n)))) + 1; }


void PlotWidget::drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits,
                                   const QLineF& line, const std::vector<int>& ticks) {
    painter.setPen(QColor(100, 100, 100));
    double startY = line.p2().y();
    double x = line.p2().x();

    for (size_t i = 0; i < ticks.size(); ++i) {
        int tick = ticks[i];
        painter.drawLine(x, startY - tick, x - TICK_SIZE, startY - tick);
        painter.drawText(x - 10 - (digits * 8), startY - tick + 4, QString::number(tickValues[i], 'f', decimalPlaces));
    }
}

void PlotWidget::drawHorizontalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits,
                                   const QLineF& line, const std::vector<int>& ticks) {
    painter.setPen(QColor(100, 100, 100));
    double startX = line.p1().x();
    double y = line.p1().y();

    for (size_t i = 0; i < ticks.size(); ++i) {
        int tick = ticks[i];
        double x = startX + tick;
        painter.drawLine(x, y, x, y + TICK_SIZE);
        painter.drawText(x - (digits * 4), y + TICK_SIZE + BAR_PLOT_X_LABEL_GAP, QString::number(tickValues[i], 'f', decimalPlaces));
    }
}