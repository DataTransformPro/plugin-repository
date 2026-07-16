#ifndef DTP_PLOTWIDGET_H
#define DTP_PLOTWIDGET_H
#include <QPaintEvent>
#include <QWidget>

/**
 * Actual plot of chart. Includes Axes
 */
class PlotWidget : public QWidget {
public:
    PlotWidget() = default;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    PlotWidget(const PlotWidget&) = delete;
    PlotWidget(const PlotWidget&&) = delete;;
    PlotWidget& operator=(const PlotWidget&) = delete;
    PlotWidget& operator=(const PlotWidget&&) = delete;
};


#endif //DTP_PLOTWIDGET_H
