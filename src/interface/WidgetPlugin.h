#ifndef DTP_WIDGETPLUGIN_H
#define DTP_WIDGETPLUGIN_H
#include <QWidget>
#include "interface/PluginInterface.h"

class WidgetPlugin : public PluginInterface {
   public:
    WidgetPlugin() = default;
    ~WidgetPlugin() override = default;

    virtual QWidget* createWidget() = 0;

    WidgetPlugin(const WidgetPlugin&) = delete;
    WidgetPlugin& operator=(const WidgetPlugin&) = delete;
    WidgetPlugin(WidgetPlugin&&) noexcept = delete;
    WidgetPlugin& operator=(WidgetPlugin&&) noexcept = delete;
};

Q_DECLARE_INTERFACE(WidgetPlugin, "org.epistatic.WidgetPlugin/1.0")

#endif  // DTP_WIDGETPLUGIN_H
