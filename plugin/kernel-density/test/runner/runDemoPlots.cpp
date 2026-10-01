#include "../../src/chart/core/BarPlot.h"

#include <QApplication>
#include <QLayout>
#include <QPalette>
#include <QPushButton>
#include <QTabWidget>
#include <QWidget>
#include <iostream>

#include "../../src/chart/core/ChartWidget.h"
#include "../../src/chart/core/CurvedLinePlot.h"
#include "../../src/chart/core/ScatterPlot.h"

using namespace plg::kde;

void initButtonPanel(QWidget* parent, QApplication* app) {
    auto* buttonPanel = new QWidget(parent);
    buttonPanel->setFixedHeight(40);
    auto* buttonLayout = new QHBoxLayout(buttonPanel);
    buttonLayout->setContentsMargins(8, 0, 8, 0);
    buttonLayout->addStretch();

    auto* closeButton = new QPushButton("Close", buttonPanel);
    buttonLayout->addWidget(closeButton);
    QObject::connect(closeButton, &QPushButton::clicked, app, &QApplication::quit);

    parent->layout()->addWidget(buttonPanel);
}

ChartWidget* buildBarPlot() {
    auto* chartWidget = new ChartWidget("Family Ages");

    std::vector data = {22, 23, 25, 57, 59};
    DataSeriesPtr series = std::make_shared<DataSeries<int>>(data);

    // std::vector data = {0.1, 0.15, 0.2, 0.23, 0.4, 0.57, 0.76, 0.81};
    // DataSeriesPtr series = std::make_shared<DataSeries<double>>(data);

    std::vector<std::string> names = {"Tom", "Adam", "Paul", "Kathy", "Serge"};
    auto* plotWidget = new BarPlot();
    chartWidget->addPlot(plotWidget);

    plotWidget->addDataSeries(names, series);

    return chartWidget;
}

ChartWidget* buildScatterPlot() {
    auto* chartWidget = new ChartWidget("Scatter Plot");

    std::vector dataX = {7, 17, 25, 26, 26, 33, 44, 46, 61, 73};
    DataSeriesPtr seriesX = std::make_shared<DataSeries<int>>(dataX);

    std::vector dataY = {15, 27, 57, 62, 64, 70, 74, 77, 81, 81};
    DataSeriesPtr seriesY = std::make_shared<DataSeries<int>>(dataY);

    // std::vector dataX ={1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // std::vector dataX = {-1, -2, -3, -4, -5, -6, -7, -8, -9, -10};
    // DataSeriesPtr seriesX = std::make_shared<DataSeries<int>>(dataX);
    //
    // std::vector dataY = {-1, -2, -3, -4, -5, -6, -7, -8, -9, -10};
    // DataSeriesPtr seriesY = std::make_shared<DataSeries<int>>(dataY);

    auto* plotWidget = new ScatterPlot();
    chartWidget->addPlot(plotWidget);

    plotWidget->addDataSeries(AxisType::X, seriesX);
    plotWidget->addDataSeries(AxisType::Y, seriesY);

    return chartWidget;
}

ChartWidget* buildCurvedLinePlot() {
    auto* chartWidget = new ChartWidget("Curved Line Plot");

    std::vector dataX = {7, 17, 25, 26, 26, 33, 44, 46, 61, 73};
    DataSeriesPtr seriesX = std::make_shared<DataSeries<int>>(dataX);

    std::vector dataY = {-22, 27, 57, 62, 64, 70, 74, 77, 81, 81};
    DataSeriesPtr seriesY = std::make_shared<DataSeries<int>>(dataY);

    auto* plotWidget = new CurvedLinePlot();
    chartWidget->addPlot(plotWidget);

    plotWidget->addDataSeries(AxisType::X, seriesX);
    plotWidget->addDataSeries(AxisType::Y, seriesY);

    return chartWidget;
}

int main(int argc, char* argv[]) {
    try {
        QApplication app(argc, argv);

        QWidget window;
        window.resize(600, 400);
        window.setWindowTitle("Charts");
        window.setAutoFillBackground(true);
        auto* layout = new QVBoxLayout();
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        window.setLayout(layout);

        auto* tabs = new QTabWidget(&window);
        tabs->addTab(buildBarPlot(), "Bar Plot");
        tabs->addTab(buildScatterPlot(), "Scatter Plot");
        tabs->addTab(buildCurvedLinePlot(), "Curved Line Plot");

        layout->addWidget(tabs, 1);
        initButtonPanel(&window, &app);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
