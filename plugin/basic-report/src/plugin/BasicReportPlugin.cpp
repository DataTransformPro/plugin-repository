#include "BasicReportPlugin.h"
#include "../report/Generator.h"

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

PluginVersion BasicReportPlugin::version() const {
    return {0, 1, 0};
}

QString BasicReportPlugin::createReport(const FileReport& fileReport) {
    Generator generator;
    QString finished = generator.createReport(fileReport);
    return finished;
}

bool BasicReportPlugin::activateLicense(const QString& pastedLicenseText) {
    return true;
}

LicenseStatus BasicReportPlugin::licenseStatus() const {
    return LicenseStatus::Valid;
}

QDate BasicReportPlugin::licenseExpiryDate() const {
    return QDate::currentDate().addYears(100);
}
