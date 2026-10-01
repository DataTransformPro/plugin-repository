#include <QPluginLoader>
#include <QLibrary>
#include <QDir>
#include <QPushButton>
#include <QVBoxLayout>
#include <iostream>
#include <QApplication>
#include <QLayout>
#include <QPushButton>
#include <QWidget>
#include <random>

#include "dtp/PluginInterface.h"
#include "dtp/KernelDensityPluginInterface.h"


void clearPlot(api::KernelDensityPluginInterface* kde) {
    kde->clearPlot();
}

void generatePlot(QWidget* parent, api::KernelDensityPluginInterface* kde) {
    kde->clearPlot();
    std::random_device rd;

    // 2. Initialize the standard 32-bit Mersenne Twister engine with the seed
    std::mt19937 gen(rd());

    // 3. Define the inclusive distribution range [min, max]
    std::uniform_int_distribution<int> distrib(1, 20);

    // 4. Generate the random number
    int random_num = distrib(gen);
    std::cout << "Random number: " << random_num << std::endl;
    QVector<api::DensityPoint> data;
    kde->setTitle(QStringLiteral("Test Density"));

    for (int i = 0; i < random_num; i++) {
        api::DensityPoint point;
        point.x = distrib(gen);
        point.density = distrib(gen);
        data.append(point);
    }
    kde->addData(data);
    parent->update();
}

void initButtonPanel(QWidget* parent, QApplication* app, api::KernelDensityPluginInterface* kde) {
    auto* buttonPanel = new QWidget(parent);
    buttonPanel->setFixedHeight(40);
    auto* buttonLayout = new QHBoxLayout(buttonPanel);
    buttonLayout->setContentsMargins(8, 0, 8, 0);
    buttonLayout->addStretch();

    auto* generateButton = new QPushButton("Create", buttonPanel);
    buttonLayout->addWidget(generateButton);
    QObject::connect(generateButton, &QPushButton::clicked, app, [parent, kde]() { generatePlot(parent, kde); });

    auto* clearButton = new QPushButton("Clear", buttonPanel);
    buttonLayout->addWidget(clearButton);
    QObject::connect(clearButton, &QPushButton::clicked, app, [kde]() { clearPlot(kde); });

    auto* closeButton = new QPushButton("Close", buttonPanel);
    buttonLayout->addWidget(closeButton);
    QObject::connect(closeButton, &QPushButton::clicked, app, &QApplication::quit);

    parent->layout()->addWidget(buttonPanel);
}

api::KernelDensityPluginInterface* loadPlugin() {
    // pluginLibrary lives at the project root
    QDir pluginsDir(QStringLiteral(PLUGIN_LIBRARY_DIR));

    QPluginLoader loader(pluginsDir.absoluteFilePath("kernel_density_plugin.dylib"));
    QObject* plugin = loader.instance();

    api::KernelDensityPluginInterface* densityPlugin = qobject_cast<api::KernelDensityPluginInterface*>(plugin);
    if (!densityPlugin) {
        std::cout << "Failed to load kernel_density_plugin plugin: " << loader.errorString().toStdString() << std::endl;
        throw std::runtime_error("Failed to load kernel_density_plugin plugin");
    }

    return densityPlugin;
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

        api::KernelDensityPluginInterface* kde = loadPlugin();

        kde->setPen(Qt::red);
        kde->setAxisPen(Qt::green);

        QWidget* chart = nullptr;
        QMetaObject::invokeMethod(dynamic_cast<QObject*>(kde), "createWidget", Q_RETURN_ARG(QWidget*, chart));
        layout->addWidget(chart, 1);
        initButtonPanel(&window, &app, kde);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
