#include "KernelDensityPlugin.h"

#include <QApplication>
#include <QLoggingCategory>
#include <algorithm>
#include <cmath>
#include <iterator>
#include <memory>

#include "../chart/core/CurvedLinePlot.h"

namespace {
Q_LOGGING_CATEGORY(LC_KDE_PLUGIN, "plugin.kde")
}

namespace plg::kde {
void KernelDensityPlugin::buildChart() {
    auto chart = std::make_unique<ChartWidget>(_title);
    auto* plot = new CurvedLinePlot();
    chart->addPlot(plot);
    if (_penColor) {
        plot->setPen(*_penColor);
    }
    if (_brushColor) {
        plot->setBrush(*_brushColor);
    }
    if (_axisColor) {
        plot->setAxisPen(*_axisColor);
    }
    // release method gives up ownership so the widget isn't deleted at the end of this function
    _chart = chart.release();
    _hostOwnsChart = false;
}

KernelDensityPlugin::KernelDensityPlugin() {
    // constructed by the host's QPluginLoader, so no exception may escape; _chart stays null on failure
    try {
        buildChart();
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::KernelDensityPlugin: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::KernelDensityPlugin: unknown exception";
    }
}

KernelDensityPlugin::~KernelDensityPlugin() {
    // once handed out via createWidget() the host owns the widget, parented or not.
    // QPluginLoader can destroy the plugin during static teardown after QApplication
    // is gone, when a QWidget can no longer be safely destroyed; leave it to process exit
    if (_chart && !_hostOwnsChart && QApplication::instance()) {
        delete _chart;
    }
}

void KernelDensityPlugin::setTitle(const QString& title) {
    try {
        _title = title;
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
            // the curve joins points in index order, so it needs them in ascending x;
            // hosts may send them in any order
            QVector<api::DensityPoint> sorted;
            sorted.reserve(data.size());

            // remove NaN/Inf
            std::ranges::copy_if(data, std::back_inserter(sorted),
                                 [](const api::DensityPoint& p) { return std::isfinite(p.x) && std::isfinite(p.density); });

            std::ranges::stable_sort(sorted, {}, &api::DensityPoint::x);

            const DataSeriesDoublePtr seriesX = std::make_shared<DataSeries<double>>();
            const DataSeriesDoublePtr seriesY = std::make_shared<DataSeries<double>>();

            seriesX->reserve(sorted.size());
            seriesY->reserve(sorted.size());

            for (const auto& point : sorted) {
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
        _penColor = penColor;
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: chart widget has been deleted";
            return;
        }
        if (auto* plot = _chart->getPlot()) {
            plot->setPen(penColor);
        } else {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: chart has no plot";
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setPen: unknown exception";
    }
}

void KernelDensityPlugin::setBrush(const QColor& brushColor) {
    try {
        _brushColor = brushColor;
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: chart widget has been deleted";
            return;
        }
        if (auto* plot = _chart->getPlot()) {
            plot->setBrush(brushColor);
        } else {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: chart has no plot";
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setBrush: unknown exception";
    }
}

void KernelDensityPlugin::setAxisPen(const QColor& penColor) {
    try {
        _axisColor = penColor;
        if (!_chart) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: chart widget has been deleted";
            return;
        }
        if (auto* plot = _chart->getPlot()) {
            plot->setAxisPen(penColor);
        } else {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: chart has no plot";
        }
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::setAxisPen: unknown exception";
    }
}

QWidget* KernelDensityPlugin::createWidget() {
    try {
        // the host owns and may delete a previously returned widget; rebuild it if so
        if (!_chart) {
            buildChart();
        } else if (_chart->parent()) {
            qCWarning(LC_KDE_PLUGIN) << "KernelDensityPlugin::createWidget: chart widget is already parented; "
                                        "returning the same instance will reparent it";
        }
        _hostOwnsChart = true;
        return _chart;
    } catch (const std::exception& e) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::createWidget: exception:" << e.what();
    } catch (...) {
        qCCritical(LC_KDE_PLUGIN) << "KernelDensityPlugin::createWidget: unknown exception";
    }
    return nullptr;
}

void KernelDensityPlugin::destroyWidgets() {
    // called by the host before unloading, so the chart's code must not outlive the plugin.
    // _chart is a QPointer, so a widget the host already deleted is skipped; deleting also
    // removes it from its parent and layout. createWidget() rebuilds it if needed again
    delete _chart;
    _hostOwnsChart = false;
}

api::PluginVersion KernelDensityPlugin::version() const {
    return {DTP_KDE_PLUGIN_VERSION_MAJOR, DTP_KDE_PLUGIN_VERSION_MINOR, DTP_KDE_PLUGIN_VERSION_PATCH};
}

/**
 * Open Source Plugins always return true, as there is no license to activate.
 */
bool KernelDensityPlugin::activateLicense(const QString& /*pastedLicenseText*/) {
    return true;
}

api::LicenseStatus KernelDensityPlugin::licenseStatus() const {
    return api::LicenseStatus::Valid;
}

QDate KernelDensityPlugin::licenseExpiryDate() const {
    return QDate::currentDate().addYears(100);
}

QString KernelDensityPlugin::pluginName() const {
    return QStringLiteral("Kernel Density Plot Plugin");
}

QString KernelDensityPlugin::pluginDescription() const {
    return QStringLiteral("A plugin that displays a kernel density plot for a single column of data");
}

void KernelDensityPlugin::clearPlot() {
    try {
        // ChartWidget::clearPlot() clears the title too, so a rebuilt chart must not restore it
        _title.clear();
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
