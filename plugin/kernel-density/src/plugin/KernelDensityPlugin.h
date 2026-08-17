#ifndef DTP_CHARTPLUGIN_H
#define DTP_CHARTPLUGIN_H
#include <QObject>
#include "dtp/WidgetPluginInterface.h"
#include "dtp/KernelDensityPluginInterface.h"
#include "../chart/core/ChartWidget.h"

class KernelDensityPlugin : public QObject, public KernelDensityPluginInterface {
    Q_OBJECT
    Q_INTERFACES(PluginInterface WidgetPluginInterface KernelDensityPluginInterface)
    Q_PLUGIN_METADATA(IID "org.epistatic.KernelDensityPlugin/1.0" FILE "KernelDensityPlugin.json")
    ChartWidget* _chart = nullptr;

   public:
    KernelDensityPlugin();
    ~KernelDensityPlugin() override;

    void setTitle(const QString& title) const override;
    QString pluginName() const override;
    QString pluginDescription() const override;
    PluginVersion version() const override;

    void clearPlot() const override;

    void setPen(const QColor& penColor) override;

    void setBrush(const QColor& penColor) override;

    void setAxisPen(const QColor& penColor) override;

    bool activateLicense(const QString& pastedLicenseText) override;
    LicenseStatus licenseStatus() const override;
    QDate licenseExpiryDate() const override;

    void addData(const QVector<DensityPoint>& data) const override;

    QWidget* createWidget() override;
};
#endif  // DTP_CHARTPLUGIN_H
