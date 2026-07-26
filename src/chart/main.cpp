#include <QApplication>
#include <QLayout>
#include <QPalette>
#include <QPushButton>
#include <QWidget>
#include <iostream>

#include "ChartWidget.h"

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

int barPlot(int argc, char* argv[]) {
    try {
        QApplication app(argc, argv);

        QWidget window;
        window.resize(600, 400);
        window.setWindowTitle("Bar Plot");
        window.setAutoFillBackground(true);
        auto* layout = new QVBoxLayout();
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        window.setLayout(layout);
        auto* chartWidget = new ChartWidget("Family Ages", &window);

        std::vector data = {22, 23, 25, 57, 59};
        DataSeriesPtr series = std::make_shared<DataSeries<int>>(data);

        // std::vector data = {0.1, 0.15, 0.2, 0.23, 0.4, 0.57, 0.76, 0.81};
        // DataSeriesPtr series = std::make_shared<DataSeries<double>>(data);

        std::vector<std::string> names = {"Tom", "Adam", "Paul", "Kathy", "Serge"};
        auto* plotWidget = new PlotWidget(PlotType::Bar);
        chartWidget->addPlot(plotWidget);

        chartWidget->addDataSeries(AxisType::X, names, series);

        layout->addWidget(chartWidget, 1);
        initButtonPanel(&window, &app);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}

int scatterPlot(int argc, char* argv[]) {
    try {
        QApplication app(argc, argv);

        QWidget window;
        window.resize(600, 400);
        window.setWindowTitle("Scatter Plot");
        window.setAutoFillBackground(true);
        auto* layout = new QVBoxLayout();
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        window.setLayout(layout);
        auto* chartWidget = new ChartWidget("Scatter Plot", &window);

        std::vector dataX = {7, 17, 25, 26, 26, 33, 44, 46, 61, 73};
        DataSeriesPtr seriesX = std::make_shared<DataSeries<int>>(dataX);

        std::vector dataY = {15, 27, 57, 62, 64, 70, 74, 77, 81, 81};
        DataSeriesPtr seriesY = std::make_shared<DataSeries<int>>(dataY);

        auto* plotWidget = new PlotWidget(PlotType::Scatter);
        chartWidget->addPlot(plotWidget);

        chartWidget->addDataSeries(AxisType::X, seriesX);
        chartWidget->addDataSeries(AxisType::Y, seriesY);

        layout->addWidget(chartWidget, 1);
        initButtonPanel(&window, &app);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}

int main(int argc, char* argv[]) { return scatterPlot(argc, argv); }
