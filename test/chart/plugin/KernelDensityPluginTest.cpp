#include "../../../src/interface/WidgetPlugin.h"

#include <catch2/catch_test_macros.hpp>
#include "catch2/matchers/catch_matchers.hpp"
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

        // cast to the abstract interface the plugin implements, not its
        // concrete class - the host never needs to link against (or even
        // know about) the concrete plugin type, only the shared interface.
        // qobject_cast returns nullptr if this .dylib isn't a WidgetPlugin
        // at all, or failed to load
        auto *widgetPlugin = qobject_cast<WidgetPlugin *>(plugin);
        if (!widgetPlugin) {
            std::cout << "Failed to load plugin " << fileName.toStdString() << ": " << loader.errorString().toStdString() << std::endl;
            continue;
        }

        PluginVersion v = widgetPlugin->version();
        std::cout << v.major << "-" << v.minor << "-" << v.patch << std::endl;
        loadedAnyPlugin = true;
    }

    return loadedAnyPlugin;
}


TEST_CASE("loadComponents finds and loads the KernelDensityPlugin", "[KernelDensityPlugin]") {
    REQUIRE(loadComponents());
}
