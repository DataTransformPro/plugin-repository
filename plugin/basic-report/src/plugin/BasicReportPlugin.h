#ifndef DTP_BASICREPORTPLUGIN_H
#define DTP_BASICREPORTPLUGIN_H
#include "dtp/ReportPluginInterface.h"

#include <QObject>

class BasicReportPlugin : public QObject, public ReportPluginInterface {
    Q_INTERFACES(PluginInterface ReportPluginInterface)
    Q_PLUGIN_METADATA(IID "org.epistatic.BasicReportPlugin/1.0" FILE "BasicReportPlugin.json")

    QString pluginName() const override;
    QString pluginDescription() const override;
    PluginVersion version() const override;
    bool activateLicense(const QString& pastedLicenseText) override;
    LicenseStatus licenseStatus() const override;
    QDate licenseExpiryDate() const override;

    QString createReport(const FileReport& fileReport) override;

   public:
    BasicReportPlugin();
    ~BasicReportPlugin() override;
};

#endif  // DTP_BASICREPORTPLUGIN_H
