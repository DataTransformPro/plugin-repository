#include "KernelDensityPlugin.h"

#include "../chart/core/CurvedLinePlot.h"

namespace plg::kde {

// TODO - logging for a plugin??

KernelDensityPlugin::KernelDensityPlugin() {
    _chart = new ChartWidget("");
    auto plot = new CurvedLinePlot();
    _chart->addPlot(plot);
}

KernelDensityPlugin::~KernelDensityPlugin() {
    // let Qt delete the plot?
}

void KernelDensityPlugin::setTitle(const QString& title) {
    _chart->setTitle(title.toStdString());
}

void KernelDensityPlugin::addData(const QVector<api::DensityPoint>& data) {
    auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot());

    DataSeriesDoublePtr seriesX = std::make_shared<DataSeries<double>>();
    DataSeriesDoublePtr seriesY = std::make_shared<DataSeries<double>>();

    for (api::DensityPoint point : data) {
        seriesX->add(point.x);
        seriesY->add(point.density);
    }

    plot->addDataSeries(AxisType::X, seriesX);
    plot->addDataSeries(AxisType::Y, seriesY);
}

void KernelDensityPlugin::setPen(const QColor& penColor) {
    auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot());
    plot->setPen(penColor);
}

void KernelDensityPlugin::setBrush(const QColor& penColor) {
    auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot());
    plot->setBrush(penColor);
}

void KernelDensityPlugin::setAxisPen(const QColor& penColor) {
    auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot());
    plot->setAxisPen(penColor);
}

QWidget* KernelDensityPlugin::createWidget() {
    return _chart;
}

api::PluginVersion KernelDensityPlugin::version() const {
    return {0, 1, 0};
}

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
    _chart->clearPlot();
}
}  // namespace plg::kde
