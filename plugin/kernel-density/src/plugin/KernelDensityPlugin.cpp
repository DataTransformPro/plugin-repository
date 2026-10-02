#include "KernelDensityPlugin.h"

#include <QLoggingCategory>
#include <memory>

#include "../chart/core/CurvedLinePlot.h"

namespace {
Q_LOGGING_CATEGORY(LC_KDE_PLUGIN, "plugin.kde")
}

namespace plg::kde {
KernelDensityPlugin::KernelDensityPlugin() {
    // constructed by the host's QPluginLoader, so no exception may escape; _chart stays null on failure
    try {
        auto chart = std::make_unique<ChartWidget>(QString());
        chart->addPlot(new CurvedLinePlot());
        _chart = chart.release();
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::KernelDensityPlugin: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::KernelDensityPlugin: unknown exception";
    }
}

KernelDensityPlugin::~KernelDensityPlugin() {
    // once handed out via createWidget() the host owns the widget; only delete it if never parented
    if (_chart && !_chart->parent()) {
        delete _chart;
    }
}

void KernelDensityPlugin::setTitle(const QString& title) {
    try {
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setTitle: chart widget has been deleted";
            return;
        }
        _chart->setTitle(title);
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setTitle: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setTitle: unknown exception";
    }
}

void KernelDensityPlugin::addData(const QVector<api::DensityPoint>& data) {
    try {
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::addData: chart widget has been deleted";
            return;
        }
        if (auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot())) {
            const DataSeriesDoublePtr seriesX = std::make_shared<DataSeries<double>>();
            const DataSeriesDoublePtr seriesY = std::make_shared<DataSeries<double>>();

            seriesX->reserve(data.size());
            seriesY->reserve(data.size());

            for (const auto& point : data) {
                seriesX->add(point.x);
                seriesY->add(point.density);
            }

            plot->setData(seriesX, seriesY);
        } else {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::addData: plot is not a CurvedLinePlot";
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::addData: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::addData: unknown exception";
    }
}

void KernelDensityPlugin::setPen(const QColor& penColor) {
    try {
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: chart widget has been deleted";
            return;
        }
        if (auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot())) {
            plot->setPen(penColor);
        } else {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: plot is not a CurvedLinePlot";
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: unknown exception";
    }
}

void KernelDensityPlugin::setBrush(const QColor& penColor) {
    try {
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: chart widget has been deleted";
            return;
        }
        if (auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot())) {
            plot->setBrush(penColor);
        } else {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: plot is not a CurvedLinePlot";
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: unknown exception";
    }
}

void KernelDensityPlugin::setAxisPen(const QColor& penColor) {
    try {
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: chart widget has been deleted";
            return;
        }
        if (auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot())) {
            plot->setAxisPen(penColor);
        } else {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: plot is not a CurvedLinePlot";
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: unknown exception";
    }
}

QWidget* KernelDensityPlugin::createWidget() {
    return _chart;
}

api::PluginVersion KernelDensityPlugin::version() const {
    return {DTP_KDE_PLUGIN_VERSION_MAJOR, DTP_KDE_PLUGIN_VERSION_MINOR, DTP_KDE_PLUGIN_VERSION_PATCH};
}

/**
 * Open Source Plugins always return true, as there is no license to activate.
 * @param pastedLicenseText
 * @return
 */
bool KernelDensityPlugin::activateLicense(const QString& pastedLicenseText) {
    return true;
}

api::LicenseStatus KernelDensityPlugin::licenseStatus() const {
    return api::LicenseStatus::Valid;
}

QDate KernelDensityPlugin::licenseExpiryDate() const {
    return QDate::currentDate().addYears(100);
}

// desired format below
QString KernelDensityPlugin::pluginName() const {
    return QStringLiteral("Kernel Density Plot Plugin");
}

QString KernelDensityPlugin::pluginDescription() const {
    return QStringLiteral("A plugin that displays a kernel density plot for a single column of data");
}

void KernelDensityPlugin::clearPlot() {
    try {
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::clearPlot: chart widget has been deleted";
            return;
        }
        _chart->clearPlot();
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::clearPlot: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::clearPlot: unknown exception";
    }
}
}  // namespace plg::kde
