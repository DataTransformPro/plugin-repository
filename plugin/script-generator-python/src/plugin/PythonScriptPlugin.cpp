#include "PythonScriptPlugin.h"

#include "../generator/PythonScriptGenerator.h"

#include <filesystem>

namespace plg::pyscript {

QString PythonScriptPlugin::pluginName() const {
    return QStringLiteral("Python Script Generator");
}

QString PythonScriptPlugin::pluginDescription() const {
    return QStringLiteral("Generate a Python script for the columns in a single data file");
}

api::PluginVersion PythonScriptPlugin::version() const {
    return {DTP_PYTHON_SCRIPT_GENERATOR_VERSION_MAJOR, DTP_PYTHON_SCRIPT_GENERATOR_VERSION_MINOR, DTP_PYTHON_SCRIPT_GENERATOR_VERSION_PATCH};
}

/**
 *
 * @param spec file details. Language is assumed to be Python, as the user has chosen this plugin
 * @param fileReport data with summary data to generate with Python
 * @param script Python script, or with error message
 */
api::PluginResult PythonScriptPlugin::createScript(const api::ScriptSpec& spec, const api::FileReport& fileReport, QTextDocument& script) {
    api::PluginResult result;
    result.plugin = pluginName();
    result.version = version();

    try {
        const PythonScriptGenerator generator(spec, fileReport);
        generator.generate(script);

        script.setMetaInformation(QTextDocument::DocumentTitle, QString::fromStdString(std::filesystem::path(fileReport.path.toStdString()).stem().string()) + ".py");

        result.success = true;
        result.code = 0;
        result.message = QStringLiteral("Script generated successfully");

    } catch (const std::exception& e) {
        result.success = false;
        result.message = QStringLiteral("Error generating script: %1").arg(e.what());

    } catch (...) {
        result.success = false;
        result.message = QStringLiteral("Unexpected Error generating script");
    }
    return result;
}

bool PythonScriptPlugin::activateLicense(const QString& pastedLicenseText) {
    return true;
}

api::LicenseStatus PythonScriptPlugin::licenseStatus() const {
    return api::LicenseStatus::Valid;
}

QDate PythonScriptPlugin::licenseExpiryDate() const {
    return QDate::currentDate().addYears(100);
}
}  // namespace plg::pyscript
