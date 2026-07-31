#ifndef DTP_WIDGETPLUGIN_H
#define DTP_WIDGETPLUGIN_H
#include <QWidget>
#include "interface/PluginInterface.h"

class WidgetPlugin : public PluginInterface {
   public:
    WidgetPlugin() = default;
    virtual ~WidgetPlugin() = default;

    virtual QWidget* createWidget() = 0;

    WidgetPlugin(const WidgetPlugin&) = delete;
    WidgetPlugin& operator=(const WidgetPlugin&) = delete;
    WidgetPlugin(WidgetPlugin&&) noexcept = delete;
    WidgetPlugin& operator=(WidgetPlugin&&) noexcept = delete;
};

#endif  // DTP_WIDGETPLUGIN_H
