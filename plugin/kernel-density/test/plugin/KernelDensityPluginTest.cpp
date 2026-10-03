#include <catch2/catch_test_macros.hpp>

#include <QDir>
#include <QJsonArray>
#include <QLabel>
#include <QPixmap>
#include <QPluginLoader>
#include <algorithm>
#include <memory>
#include <random>

#include "dtp/KernelDensityPluginInterface.h"
#include "dtp/WidgetPluginInterface.h"

namespace {
// QPluginLoader shares one plugin instance per library across the whole process,
// so every test sees the same KernelDensityPlugin
QPluginLoader& pluginLoader() {
    static QPluginLoader loader(QDir(QStringLiteral(PLUGIN_LIBRARY_DIR)).absoluteFilePath("kernel_density_plugin"));
    return loader;
}

api::KernelDensityPluginInterface* densityPlugin() {
    auto* kde = qobject_cast<api::KernelDensityPluginInterface*>(pluginLoader().instance());
    INFO(pluginLoader().errorString().toStdString());
    REQUIRE(kde != nullptr);
    return kde;
}

api::WidgetPluginInterface* widgetPlugin() {
    auto* widget = qobject_cast<api::WidgetPluginInterface*>(pluginLoader().instance());
    REQUIRE(widget != nullptr);
    return widget;
}

QVector<api::DensityPoint> densityPoints(int count) {
    QVector<api::DensityPoint> data;
    for (int i = 0; i < count; ++i) {
        data.append({static_cast<double>(i), static_cast<double>((i * 7) % 5)});
    }
    return data;
}

QImage render(QWidget* widget) {
    widget->resize(400, 300);
    QPixmap pixmap(widget->size());
    pixmap.fill(Qt::white);
    widget->render(&pixmap);
    return pixmap.toImage();
}
}  // namespace

TEST_CASE("KernelDensityPlugin loads through QPluginLoader and implements every interface", "[KernelDensityPlugin]") {
    QObject* plugin = pluginLoader().instance();
    INFO(pluginLoader().errorString().toStdString());
    REQUIRE(plugin != nullptr);

    REQUIRE(qobject_cast<api::PluginInterface*>(plugin) != nullptr);
    REQUIRE(qobject_cast<api::KernelDensityPluginInterface*>(plugin) != nullptr);
    REQUIRE(qobject_cast<api::WidgetPluginInterface*>(plugin) != nullptr);
}

TEST_CASE("KernelDensityPlugin metadata advertises the same IIDs as plugin-api", "[KernelDensityPlugin]") {
    const QJsonObject metaData = pluginLoader().metaData();
    const QJsonObject custom = metaData.value("MetaData").toObject();
    const QString kdeIid = qobject_interface_iid<api::KernelDensityPluginInterface*>();

    REQUIRE(metaData.value("IID").toString() == kdeIid);
    REQUIRE(custom.value("KeyInterface").toString() == kdeIid);

    const QJsonArray implemented = custom.value("ImplementedInterfaces").toArray();
    REQUIRE(implemented.contains(QString(qobject_interface_iid<api::PluginInterface*>())));
    REQUIRE(implemented.contains(kdeIid));
    REQUIRE(implemented.contains(QString(qobject_interface_iid<api::WidgetPluginInterface*>())));
}

TEST_CASE("KernelDensityPlugin reports its name, description and license", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();

    REQUIRE_FALSE(kde->pluginName().isEmpty());
    REQUIRE_FALSE(kde->pluginDescription().isEmpty());
    REQUIRE(kde->activateLicense(QString()));
    REQUIRE(kde->licenseStatus() == api::LicenseStatus::Valid);
}

TEST_CASE("KernelDensityPlugin createWidget returns the same widget while it is alive", "[KernelDensityPlugin]") {
    QWidget* first = widgetPlugin()->createWidget();
    REQUIRE(first != nullptr);

    REQUIRE(widgetPlugin()->createWidget() == first);
}

TEST_CASE("KernelDensityPlugin setTitle is shown on the widget", "[KernelDensityPlugin]") {
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);

    densityPlugin()->setTitle(QStringLiteral("Density"));

    auto* label = widget->findChild<QLabel*>();
    REQUIRE(label != nullptr);
    REQUIRE(label->text() == QStringLiteral("Density"));
}

TEST_CASE("KernelDensityPlugin renders 0, 1, 2 and many points without crashing", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);

    for (int count : {0, 1, 2, 50}) {
        INFO("points: " << count);
        REQUIRE_NOTHROW(kde->addData(densityPoints(count)));
        REQUIRE_NOTHROW(render(widget));
    }
    REQUIRE_NOTHROW(kde->clearPlot());
    REQUIRE_NOTHROW(render(widget));
}

TEST_CASE("KernelDensityPlugin setters are safe and createWidget rebuilds after the host deletes the widget",
          "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    // the host owns the widget it is given and may delete it
    delete widgetPlugin()->createWidget();

    REQUIRE_NOTHROW(kde->setTitle(QStringLiteral("Gone")));
    REQUIRE_NOTHROW(kde->setPen(Qt::red));
    REQUIRE_NOTHROW(kde->setBrush(Qt::blue));
    REQUIRE_NOTHROW(kde->setAxisPen(Qt::green));
    REQUIRE_NOTHROW(kde->addData(densityPoints(3)));
    REQUIRE_NOTHROW(kde->clearPlot());

    std::unique_ptr<QWidget> rebuilt(widgetPlugin()->createWidget());
    REQUIRE(rebuilt != nullptr);
    REQUIRE_NOTHROW(kde->addData(densityPoints(3)));
    REQUIRE_NOTHROW(render(rebuilt.get()));
}

TEST_CASE("KernelDensityPlugin keeps the title set while the host had deleted the widget", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    delete widgetPlugin()->createWidget();

    kde->setTitle(QStringLiteral("Remembered"));

    std::unique_ptr<QWidget> rebuilt(widgetPlugin()->createWidget());
    REQUIRE(rebuilt != nullptr);
    auto* label = rebuilt->findChild<QLabel*>();
    REQUIRE(label != nullptr);
    REQUIRE(label->text() == QStringLiteral("Remembered"));
}

TEST_CASE("KernelDensityPlugin addData draws unsorted points the same as sorted points", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);

    const QVector<api::DensityPoint> sorted = densityPoints(20);
    QVector<api::DensityPoint> shuffled = sorted;
    std::shuffle(shuffled.begin(), shuffled.end(), std::mt19937(42));
    REQUIRE(shuffled.constFirst().x != sorted.constFirst().x);

    kde->addData(sorted);
    const QImage expected = render(widget);
    kde->addData(shuffled);

    REQUIRE(render(widget) == expected);
}
