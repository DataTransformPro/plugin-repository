#include "RScriptPlugin.h"

#include "../../../basic-report/build-debug/_deps/plugin_api-src/src/dtp/model/PluginResult.h"
#include "../generator/RScriptGenerator.h"

namespace plg::rscript {

QString RScriptPlugin::pluginName() const {
    return QStringLiteral("R Script Generator");
}

QString RScriptPlugin::pluginDescription() const {
    return QStringLiteral("Generate an R script for the columns in a single data file");
}

api::PluginVersion RScriptPlugin::version() const {
    return {DTP_R_SCRIPT_GENERATOR_VERSION_MAJOR, DTP_R_SCRIPT_GENERATOR_VERSION_MINOR, DTP_R_SCRIPT_GENERATOR_VERSION_PATCH};
}

/**
 *
 * @param spec client must ensure spec.language == api::ScriptLanguage::R
 * @param fileReport data with summary data to generate with R
 * @param script R script, or with error message
 */
api::PluginResult RScriptPlugin::createScript(const api::ScriptSpec& spec, const api::FileReport& fileReport, QTextDocument& script) {
    api::PluginResult result;
    result.plugin = pluginName();
    result.version = version();

    if (spec.language != api::ScriptLanguage::R) {
        result.success = false;
        result.message = QStringLiteral("Error in Script Plugin: Spec language must be R");
        return result;
    }
    try {
        const RScriptGenerator generator(spec, fileReport);
        generator.generate(script);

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

bool RScriptPlugin::activateLicense(const QString& pastedLicenseText) {
    return true;
}

api::LicenseStatus RScriptPlugin::licenseStatus() const {
    return api::LicenseStatus::Valid;
}

QDate RScriptPlugin::licenseExpiryDate() const {
    return QDate::currentDate().addYears(100);
}
}  // namespace plg::rscript
