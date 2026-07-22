#include <iostream>
#include <QApplication>
#include <QPalette>
#include <QPushButton>
#include <QWidget>

#include <QLayout>
#include "ChartWidget.h"


void initButtonPanel(QWidget* parent, QApplication* app){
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
int main(int argc, char* argv[]){
    try {
        QApplication app(argc, argv);

        QWidget window;
        window.resize(600, 400);
        window.setWindowTitle("Chart");
        window.setAutoFillBackground(true);
        QPalette palette = window.palette();
        palette.setColor(QPalette::Window, Qt::yellow);
        window.setPalette(palette);
        auto* layout = new QVBoxLayout();
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        window.setLayout(layout);
        auto* chartWidget = new ChartWidget("Family Ages", &window);

        std::vector data = {22, 23, 25, 57, 59};
        // std::vector data = {1000,4000,3000,2000,6000,7000,9000, 13000};
        DataSeriesPtr series = std::make_shared<DataSeries<int>>(data);

        // std::vector data = {0.1, 0.2, 0.23, 0.4, 0.57, 0.76};
        // DataSeriesPtr series = std::make_shared<DataSeries<double>>(data);

        std::vector<std::string> names = {"Tom", "Adam", "Paul", "Kathy", "Serge"};
        auto* plotWidget = new PlotWidget(PlotType::Bar);
        chartWidget->addPlot(plotWidget);

        chartWidget->addDataSeries(AxisType::X, names, series);

        layout->addWidget(chartWidget, 1);
        initButtonPanel(&window, &app);
        window.show();
        return app.exec();
    }catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}
