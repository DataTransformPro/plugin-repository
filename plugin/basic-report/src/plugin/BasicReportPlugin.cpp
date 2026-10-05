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

void BasicReportPlugin::createReport(const api::FileReport& fileReport, QTextDocument& document) {
    const Generator generator;
    generator.createReport(fileReport, document);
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
