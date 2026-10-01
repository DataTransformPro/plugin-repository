#ifndef DTP_BASICREPORTPLUGIN_H
#define DTP_BASICREPORTPLUGIN_H
#include "dtp/ReportPluginInterface.h"

#include <QObject>

namespace plg::report {

class BasicReportPlugin : public QObject, public api::ReportPluginInterface {
    Q_INTERFACES(api::PluginInterface api::ReportPluginInterface)
    Q_PLUGIN_METADATA(IID "org.epistatic.BasicReportPlugin/1.0" FILE "BasicReportPlugin.json")

    QString pluginName() const override;
    QString pluginDescription() const override;
    api::PluginVersion version() const override;
    bool activateLicense(const QString& pastedLicenseText) override;
    api::LicenseStatus licenseStatus() const override;
    QDate licenseExpiryDate() const override;

    QString createReport(const api::FileReport& fileReport) override;

   public:
    BasicReportPlugin();
    ~BasicReportPlugin() override;
};

}  // namespace plg::report

#endif  // DTP_BASICREPORTPLUGIN_H
