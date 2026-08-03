#ifndef DTP_WIDGETPLUGIN_H
#define DTP_WIDGETPLUGIN_H
#include <QWidget>
#include "interface/PluginInterface.h"

class WidgetPluginInterface : public PluginInterface {
   public:
    WidgetPluginInterface() = default;
    ~WidgetPluginInterface() override = default;

    virtual QWidget* createWidget() = 0;

    WidgetPluginInterface(const WidgetPluginInterface&) = delete;
    WidgetPluginInterface& operator=(const WidgetPluginInterface&) = delete;
    WidgetPluginInterface(WidgetPluginInterface&&) noexcept = delete;
    WidgetPluginInterface& operator=(WidgetPluginInterface&&) noexcept = delete;
};

Q_DECLARE_INTERFACE(WidgetPluginInterface, "org.epistatic.WidgetPlugin/1.0")

#endif  // DTP_WIDGETPLUGIN_H
