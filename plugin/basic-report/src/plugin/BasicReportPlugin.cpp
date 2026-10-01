#include "BasicReportPlugin.h"
#include "../report/Generator.h"

namespace plg::report {

BasicReportPlugin::BasicReportPlugin() {
}

BasicReportPlugin::~BasicReportPlugin() {
}

QString BasicReportPlugin::pluginName() const {
    return QStringLiteral("Basic Report Plugin");
}

QString BasicReportPlugin::pluginDescription() const {
    return QStringLiteral("Generate Report for each column in a single data file");
}

api::PluginVersion BasicReportPlugin::version() const {
    return {0, 1, 0};
}

QString BasicReportPlugin::createReport(const api::FileReport& fileReport) {
    Generator generator;
    QString finished = generator.createReport(fileReport);
    return finished;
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
