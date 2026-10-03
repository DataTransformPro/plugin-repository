#include <catch2/catch_test_macros.hpp>

#include <QDir>
#include <QJsonArray>
#include <QLabel>
#include <QPixmap>
#include <QPluginLoader>
#include <algorithm>
#include <limits>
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

QVector<api::DensityPoint> sortedPoints(int count) {
    QVector<api::DensityPoint> data;
    for (int i = 0; i < count; ++i) {
        data.append({static_cast<double>(i), static_cast<double>((i * 7) % 5)});
    }
    return data;
}

QVector<api::DensityPoint> unsortedPoints(int count) {
    QVector<api::DensityPoint> data;
    for (int i = 0; i < count; ++i) {
        data.append({static_cast<double>((i * 7) % count), static_cast<double>(i)});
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

TEST_CASE("KD Plugin loads via QPluginLoader and implements every interface", "[KernelDensityPlugin]") {
    QObject* plugin = pluginLoader().instance();
    INFO(pluginLoader().errorString().toStdString());
    REQUIRE(plugin != nullptr);

    REQUIRE(qobject_cast<api::PluginInterface*>(plugin) != nullptr);
    REQUIRE(qobject_cast<api::KernelDensityPluginInterface*>(plugin) != nullptr);
    REQUIRE(qobject_cast<api::WidgetPluginInterface*>(plugin) != nullptr);
}

TEST_CASE("KD Plugin metadata advertises the same IIDs as plugin-api", "[KernelDensityPlugin]") {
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

TEST_CASE("KD Plugin reports its name, description and license", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();

    REQUIRE_FALSE(kde->pluginName().isEmpty());
    REQUIRE_FALSE(kde->pluginDescription().isEmpty());
    REQUIRE(kde->activateLicense(QString()));
    REQUIRE(kde->licenseStatus() == api::LicenseStatus::Valid);
}

TEST_CASE("KD Plugin createWidget returns the same widget while it is alive", "[KernelDensityPlugin]") {
    QWidget* first = widgetPlugin()->createWidget();
    REQUIRE(first != nullptr);

    REQUIRE(widgetPlugin()->createWidget() == first);
}

TEST_CASE("KD Plugin setTitle is shown on the widget", "[KernelDensityPlugin]") {
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);

    densityPlugin()->setTitle(QStringLiteral("Density"));

    auto* label = widget->findChild<QLabel*>();
    REQUIRE(label != nullptr);
    REQUIRE(label->text() == QStringLiteral("Density"));
}

TEST_CASE("KD Plugin renders 0, 1, 2 and many points without crashing", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);

    for (int count : {0, 1, 2, 50}) {
        INFO("points: " << count);
        REQUIRE_NOTHROW(kde->addData(sortedPoints(count)));
        REQUIRE_NOTHROW(render(widget));
    }
    REQUIRE_NOTHROW(kde->clearPlot());
    REQUIRE_NOTHROW(render(widget));
}

TEST_CASE("KD Plugin setters OK and createWidget rebuilds after host deletes widget", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    // the host owns the widget it is given and may delete it
    delete widgetPlugin()->createWidget();

    REQUIRE_NOTHROW(kde->setTitle(QStringLiteral("Gone")));
    REQUIRE_NOTHROW(kde->setPen(Qt::red));
    REQUIRE_NOTHROW(kde->setBrush(Qt::blue));
    REQUIRE_NOTHROW(kde->setAxisPen(Qt::green));
    REQUIRE_NOTHROW(kde->addData(sortedPoints(3)));
    REQUIRE_NOTHROW(kde->clearPlot());

    std::unique_ptr<QWidget> rebuilt(widgetPlugin()->createWidget());
    REQUIRE(rebuilt != nullptr);
    REQUIRE_NOTHROW(kde->addData(sortedPoints(3)));
    REQUIRE_NOTHROW(render(rebuilt.get()));
}

TEST_CASE("KD Plugin keeps the title set while the host had deleted the widget", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    delete widgetPlugin()->createWidget();

    kde->setTitle(QStringLiteral("Remembered"));

    std::unique_ptr<QWidget> rebuilt(widgetPlugin()->createWidget());
    REQUIRE(rebuilt != nullptr);
    auto* label = rebuilt->findChild<QLabel*>();
    REQUIRE(label != nullptr);
    REQUIRE(label->text() == QStringLiteral("Remembered"));
}

TEST_CASE("KD Plugin addData draws unsorted points the same as sorted points", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);

    const QVector<api::DensityPoint> unsorted = unsortedPoints(20);
    kde->addData(unsorted);
    const QImage shouldBeSorted = render(widget);

    QVector<api::DensityPoint> sorted = unsorted;
    std::ranges::sort(sorted, {}, &api::DensityPoint::x);
    kde->addData(sorted);

    const QImage expected = render(widget);
    REQUIRE(shouldBeSorted == expected);
}

TEST_CASE("KD Plugin addData drops NaN and Inf points", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);

    const QVector<api::DensityPoint> clean = sortedPoints(10);
    kde->addData(clean);
    const QImage expected = render(widget);

    constexpr double nan = std::numeric_limits<double>::quiet_NaN();
    constexpr double inf = std::numeric_limits<double>::infinity();
    QVector<api::DensityPoint> dirty = clean;
    dirty.insert(3, {nan, 1.0});
    dirty.insert(6, {2.5, inf});
    dirty.append({-inf, nan});
    kde->addData(dirty);

    REQUIRE(render(widget) == expected);
}

TEST_CASE("KD Plugin re-applies cached colours when rebuilding a deleted widget", "[KernelDensityPlugin]") {
    api::KernelDensityPluginInterface* kde = densityPlugin();
    // the loader shares one plugin, so render the coloured chart on a live widget for the expected image
    QWidget* widget = widgetPlugin()->createWidget();
    REQUIRE(widget != nullptr);
    kde->setPen(Qt::red);
    kde->setBrush(Qt::blue);
    kde->setAxisPen(Qt::green);
    kde->addData(sortedPoints(10));
    const QImage expected = render(widget);

    delete widget;
    std::unique_ptr<QWidget> rebuilt(widgetPlugin()->createWidget());
    REQUIRE(rebuilt != nullptr);
    kde->addData(sortedPoints(10));

    REQUIRE(render(rebuilt.get()) == expected);
}
