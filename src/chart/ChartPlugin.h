#ifndef DTP_CHARTPLUGIN_H
#define DTP_CHARTPLUGIN_H
#include "../interface/WidgetPlugin.h"

class ChartPlugin : public WidgetPlugin {
   public:
    ChartPlugin();
    ~ChartPlugin();

    QWidget* createWidget() override;
};

#endif  // DTP_CHARTPLUGIN_H
