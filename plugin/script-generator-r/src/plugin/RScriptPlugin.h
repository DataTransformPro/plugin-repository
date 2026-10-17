#ifndef DTP_RSCRIPTPLUGIN_H
#define DTP_RSCRIPTPLUGIN_H
#include "dtp/ScriptPluginInterface.h"
#include "dtp/Version.h"
#include "dtp/model/PluginResult.h"

#include <QObject>

namespace plg::rscript {

/**
 * generates an R script for the data in a single data file
 */
class RScriptPlugin : public QObject, public api::ScriptPluginInterface {
    Q_OBJECT
    Q_INTERFACES(api::PluginInterface api::ScriptPluginInterface)
    Q_PLUGIN_METADATA(IID DTP_PLUGIN_INTERFACE("org.epistatic.ScriptPluginInterface") FILE "RScriptGenerator.json")

   public:
    RScriptPlugin() = default;

    ~RScriptPlugin() override = default;

    QString pluginName() const override;

    QString pluginDescription() const override;

    api::PluginVersion version() const override;

    bool activateLicense(const QString& pastedLicenseText) override;

    api::LicenseStatus licenseStatus() const override;

    QDate licenseExpiryDate() const override;

    api::PluginResult createScript(const api::ScriptSpec& spec, const api::FileReport& fileReport, QTextDocument& script) override;
};

}  // namespace plg::rscript

#endif  // DTP_RSCRIPTPLUGIN_H
