#include "KernelDensityPlugin.h"

#include "../core/CurvedLinePlot.h"

// TODO - logging for a plugin??

KernelDensityPlugin::KernelDensityPlugin() {
    _chart = new ChartWidget("");
    auto plot = new CurvedLinePlot();
    _chart->addPlot(plot);
}
KernelDensityPlugin::~KernelDensityPlugin() {
    // let Qt delete the plot?
}
void KernelDensityPlugin::setTitle(const QString& title) const { _chart->setTitle(title.toStdString()); }

void KernelDensityPlugin::addData(QVector<DensityPoint> data) const {
    auto* plot = dynamic_cast<CurvedLinePlot*>(_chart->getPlot());

    DataSeriesDoublePtr seriesX = std::make_shared<DataSeries<double>>();
    DataSeriesDoublePtr seriesY = std::make_shared<DataSeries<double>>();

    for (DensityPoint point : data) {
        seriesX->add(point.x);
        seriesY->add(point.density);
    }

    plot->addDataSeries(AxisType::X, seriesX);
    plot->addDataSeries(AxisType::Y, seriesY);

}
QWidget* KernelDensityPlugin::createWidget() {
    return _chart;
}
