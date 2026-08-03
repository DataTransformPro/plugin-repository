#ifndef DTP_CHARTPLUGIN_H
#define DTP_CHARTPLUGIN_H
#include <QObject>

#include "../../../interface/WidgetPluginInterface.h"
#include "../../../interface/KernelDensityInterface.h"
#include "../../chart/core/ChartWidget.h"

// QObject-derived (not just a WidgetPlugin) so this class can actually be
// discovered and instantiated by QPluginLoader, and cast to via
// qobject_cast - without Q_OBJECT/Q_PLUGIN_METADATA the built .dylib has no
// Qt plugin metadata at all, and QPluginLoader::instance() returns nullptr.
class KernelDensityPlugin : public QObject, public KernelDensityInterface {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "org.epistatic.KernelDensityPlugin/1.0")
    Q_INTERFACES(PluginInterface WidgetPluginInterface KernelDensityInterface)

    ChartWidget* _chart = nullptr;

   public:
    KernelDensityPlugin();
    ~KernelDensityPlugin() override;

    void setTitle(const QString& title) const override;

    PluginVersion version() override;
    bool activateLicense(const QString& pastedLicenseText) override;
    LicenseStatus licenseStatus() const override;
    QDate licenseExpiryDate() const override;

    void addData(QVector<DensityPoint> data) const override;

    QWidget* createWidget() override;
};

#endif  // DTP_CHARTPLUGIN_H
