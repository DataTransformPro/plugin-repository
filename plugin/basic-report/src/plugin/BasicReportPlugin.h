#ifndef DTP_BASICREPORTPLUGIN_H
#define DTP_BASICREPORTPLUGIN_H
#include "dtp/ReportPluginInterface.h"
#include "dtp/Version.h"

#include <QObject>

namespace plg::report {

/**
 * returns data formatted as a plain string
 */
class BasicReportPlugin : public QObject, public api::ReportPluginInterface {
    Q_OBJECT
    Q_INTERFACES(api::PluginInterface api::ReportPluginInterface)
    Q_PLUGIN_METADATA(IID DTP_PLUGIN_INTERFACE("org.epistatic.ReportPluginInterface") FILE "BasicReportPlugin.json")

   public:
    BasicReportPlugin() = default;

    ~BasicReportPlugin() override = default;

    QString pluginName() const override;

    QString pluginDescription() const override;

    api::PluginVersion version() const override;

    bool activateLicense(const QString& pastedLicenseText) override;

    api::LicenseStatus licenseStatus() const override;

    QDate licenseExpiryDate() const override;

    api::PluginResult createReport(const api::FileReport& fileReport, QTextDocument& document) override;
};

}  // namespace plg::report

#endif  // DTP_BASICREPORTPLUGIN_H
