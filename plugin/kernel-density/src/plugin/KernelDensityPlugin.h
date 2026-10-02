#ifndef DTP_KERNELDENSITYPLUGIN_H
#define DTP_KERNELDENSITYPLUGIN_H
#include <QObject>
#include <QPointer>
#include "dtp/Version.h"
#include "dtp/KernelDensityPluginInterface.h"
#include "../chart/core/ChartWidget.h"
#include "dtp/WidgetPluginInterface.h"

namespace plg::kde {

class KernelDensityPlugin : public QObject, public api::KernelDensityPluginInterface, public api::WidgetPluginInterface {
    Q_OBJECT
    Q_INTERFACES(api::PluginInterface api::KernelDensityPluginInterface api::WidgetPluginInterface)
    Q_PLUGIN_METADATA(IID DTP_PLUGIN_INTERFACE("org.epistatic.KernelDensityPluginInterface") FILE "KernelDensityPlugin.json")
    QPointer<ChartWidget> _chart;

   public:
    KernelDensityPlugin();

    ~KernelDensityPlugin() override;

    void setTitle(const QString& title) override;

    QString pluginName() const override;

    QString pluginDescription() const override;

    api::PluginVersion version() const override;

    void clearPlot() override;

    void setPen(const QColor& penColor) override;

    void setBrush(const QColor& brushColor) override;

    void setAxisPen(const QColor& penColor) override;

    bool activateLicense(const QString& pastedLicenseText) override;

    api::LicenseStatus licenseStatus() const override;

    QDate licenseExpiryDate() const override;

    void addData(const QVector<api::DensityPoint>& data) override;

    QWidget* createWidget() override;
};
}  // namespace plg::kde

#endif  // DTP_KERNELDENSITYPLUGIN_H
