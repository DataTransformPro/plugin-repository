#include "BasicReportPlugin.h"
#include "../report/Generator.h"

namespace plg::report {

QString BasicReportPlugin::pluginName() const {
    return QStringLiteral("Basic Report Plugin");
}

QString BasicReportPlugin::pluginDescription() const {
    return QStringLiteral("Generate Report for each column in a single data file");
}

api::PluginVersion BasicReportPlugin::version() const {
    return {DTP_BASIC_REPORT_PLUGIN_VERSION_MAJOR, DTP_BASIC_REPORT_PLUGIN_VERSION_MINOR, DTP_BASIC_REPORT_PLUGIN_VERSION_PATCH};
}

api::PluginResult BasicReportPlugin::createReport(const api::FileReport& fileReport, QTextDocument& document) {
    api::PluginResult result;
    result.plugin = pluginName();
    result.version = version();
    try {
        Generator::createReport(fileReport, document);
        result.success = true;
        result.code = 0;
        result.message = QStringLiteral("Report generated successfully");

    } catch (const std::exception& e) {
        result.success = false;
        result.message = QStringLiteral("Error generating report: %1").arg(e.what());

    } catch (...) {
        result.success = false;
        result.message = QStringLiteral("Unexpected Error generating report");
    }
    return result;
}

bool BasicReportPlugin::activateLicense(const QString& pastedLicenseText) {
    return true;
}

api::LicenseStatus BasicReportPlugin::licenseStatus() const {
    return api::LicenseStatus::Valid;
}

QDate BasicReportPlugin::licenseExpiryDate() const {
    return QDate::currentDate().addYears(100);
}
}  // namespace plg::report
