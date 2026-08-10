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

#include "dtp/PluginInterface.h"
#include "dtp/KernelDensityPluginInterface.h"

class KernelDensityInterface;

void clearPlot(KernelDensityPluginInterface* kde) {
    kde->clearPlot();
}

void initButtonPanel(QWidget* parent, QApplication* app, KernelDensityPluginInterface* kde) {
    auto* buttonPanel = new QWidget(parent);
    buttonPanel->setFixedHeight(40);
    auto* buttonLayout = new QHBoxLayout(buttonPanel);
    buttonLayout->setContentsMargins(8, 0, 8, 0);
    buttonLayout->addStretch();

    auto* clearButton = new QPushButton("Clear", buttonPanel);
    buttonLayout->addWidget(clearButton);
    QObject::connect(clearButton, &QPushButton::clicked, app, [kde]() { clearPlot(kde); });

    auto* closeButton = new QPushButton("Close", buttonPanel);
    buttonLayout->addWidget(closeButton);
    QObject::connect(closeButton, &QPushButton::clicked, app, &QApplication::quit);

    parent->layout()->addWidget(buttonPanel);
}

KernelDensityPluginInterface* loadPlugin() {
    // pluginLibrary lives at the project root
    QDir pluginsDir(QStringLiteral(PLUGIN_LIBRARY_DIR));

    QPluginLoader loader(pluginsDir.absoluteFilePath("kernel_density_plugin.dylib"));
    QObject* plugin = loader.instance();

    KernelDensityPluginInterface* densityPlugin = qobject_cast<KernelDensityPluginInterface*>(plugin);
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

        KernelDensityPluginInterface* kde = loadPlugin();
        kde->setTitle(QStringLiteral("Test Density"));
        kde->addData({{0.0, 0.1}, {1.0, 0.4}, {2.0, 0.2}});

        layout->addWidget(kde->createWidget(), 1);
        initButtonPanel(&window, &app, kde);
        window.show();
        return app.exec();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
