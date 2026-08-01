#include "../../src/chart/core/BarPlot.h"

#include <QApplication>
#include <QLayout>
#include <QPalette>
#include <QPushButton>
#include <QTabWidget>
#include <QWidget>
#include <iostream>

#include "../../src/chart/core/ChartWidget.h"

#include <QApplication>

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
        // tabs->addTab(foo, "Plugin");
        tabs->setStyleSheet("background-color: #2b2b2b;");

        layout->addWidget(tabs, 1);
        initButtonPanel(&window, &app);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
