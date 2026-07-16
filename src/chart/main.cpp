#include <QApplication>
#include <QPalette>
#include <QPushButton>
#include <QWidget>

#include <QLayout>
#include "ChartWidget.h"

int main(int argc, char* argv[]){
    QApplication app(argc, argv);

    QWidget window;
    window.resize(600, 400);
    window.setWindowTitle("Chart");
    window.setAutoFillBackground(true);
    QPalette palette = window.palette();
    palette.setColor(QPalette::Window, Qt::yellow);
    window.setPalette(palette);
    QLayout* layout = new QVBoxLayout();
    window.setLayout(layout);
    auto* chartWidget = new ChartWidget(&window);

    auto* plotWidget = new PlotWidget();
    chartWidget->addPlot(plotWidget);

    layout->addWidget(chartWidget);
    //chartWidget->setGeometry(0, 0, 600, 350);

    auto* closeButton = new QPushButton("Close", &window);
    closeButton->move(520, 360);
    QObject::connect(closeButton, &QPushButton::clicked, &app, &QApplication::quit);
    window.show();

    return app.exec();
}
