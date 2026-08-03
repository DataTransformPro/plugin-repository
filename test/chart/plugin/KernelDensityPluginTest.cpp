#include <catch2/catch_test_macros.hpp>
#include "catch2/matchers/catch_matchers.hpp"
#include "interface/PluginInterface.h"
#include "interface/KernelDensityInterface.h"

#include <QtTest/qtestcase.h>
#include <QPluginLoader>
#include <QLibrary>
#include <QDir>
#include <iostream>

// returns true once at least one WidgetPlugin has actually been found and
// loaded from PLUGIN_LIBRARY_DIR (currently just kernel_density_plugin.dylib)
bool loadComponents() {
    // pluginLibrary lives at the project root, populated by kernel_density_plugin's post-build copy step
    QDir pluginsDir(QStringLiteral(PLUGIN_LIBRARY_DIR));
    bool loadedAnyPlugin = false;

    for (const QString &fileName : pluginsDir.entryList(QDir::Files)) {
        if (!QLibrary::isLibrary(fileName)) {
            continue;
        }

        QPluginLoader loader(pluginsDir.absoluteFilePath(fileName));
        QObject *plugin = loader.instance();

        // cast to the abstract interfaces the plugin implements, not its
        // concrete class - the host never needs to link against (or even
        // know about) the concrete plugin type, only the shared interfaces.
        // qobject_cast returns nullptr if this .dylib doesn't implement the
        // requested interface, or failed to load
        auto *pluginInterface = qobject_cast<PluginInterface *>(plugin);
        if (!pluginInterface) {
            std::cout << "Failed to load plugin " << fileName.toStdString() << ": " << loader.errorString().toStdString() << std::endl;
            continue;
        }

        // kernel-density-specific behavior lives behind its own interface,
        // castable the same way, still without any closed-source header
        auto *densityPlugin = qobject_cast<KernelDensityInterface *>(plugin);
        if (!densityPlugin) {
            std::cout << "Plugin " << fileName.toStdString() << " does not implement KernelDensityInterface" << std::endl;
            continue;
        }

        densityPlugin->setTitle(QStringLiteral("Test Density"));
        densityPlugin->addData({{0.0, 0.1}, {1.0, 0.4}, {2.0, 0.2}});

        loadedAnyPlugin = true;
    }

    return loadedAnyPlugin;
}


TEST_CASE("loadComponents finds and loads the KernelDensityPlugin", "[KernelDensityPlugin]") {
    REQUIRE(loadComponents());
}
