#ifndef DTP_CHARTPLUGIN_H
#define DTP_CHARTPLUGIN_H
#include <QObject>

#include "../../interface/WidgetPlugin.h"
#include "../../chart/core/ChartWidget.h"

struct DensityPoint {
    double x;
    double density;
};

// QObject-derived (not just a WidgetPlugin) so this class can actually be
// discovered and instantiated by QPluginLoader, and cast to via
// qobject_cast - without Q_OBJECT/Q_PLUGIN_METADATA the built .dylib has no
// Qt plugin metadata at all, and QPluginLoader::instance() returns nullptr.
class KernelDensityPlugin : public QObject, public WidgetPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.epistatic.WidgetPlugin/1.0")
    Q_INTERFACES(PluginInterface WidgetPlugin)

    ChartWidget* _chart = nullptr;

   public:
    KernelDensityPlugin();
    ~KernelDensityPlugin() override;

    void setTitle(const QString& title) const;

    PluginVersion version() override;
    bool activateLicense(const QString& pastedLicenseText) override;
    LicenseStatus licenseStatus() const override;
    QDate licenseExpiryDate() const override;

    // QVector (not std::vector) because Qt's containers are more ABI-stable
    // across builds using the same Qt version, and the host app and this
    // plugin already share Qt across the plugin boundary.
    void addData(QVector<DensityPoint> data) const;

    QWidget* createWidget() override;
};

#endif  // DTP_CHARTPLUGIN_H
