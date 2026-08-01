#ifndef DTP_CHARTPLUGIN_H
#define DTP_CHARTPLUGIN_H
#include "../../interface/WidgetPlugin.h"

struct DensityPoint {
    double x;
    double density;
};

class KernelDensityPlugin : public WidgetPlugin {
   public:
    KernelDensityPlugin();
    ~KernelDensityPlugin() override;

    void setTitle(const QString& title);

    // QVector (not std::vector) because Qt's containers are more ABI-stable
    // across builds using the same Qt version, and the host app and this
    // plugin already share Qt across the plugin boundary.
    void addData(QVector<DensityPoint> data);

    QWidget* createWidget() override;
};

Q_DECLARE_INTERFACE(KernelDensityPlugin, "org.epistatic.KernelDensityPlugin/1.0")

#endif  // DTP_CHARTPLUGIN_H
