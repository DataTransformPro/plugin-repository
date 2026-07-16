#ifndef DTP_CHARTWIDGET_H
#define DTP_CHARTWIDGET_H
#include <qboxlayout.h>
#include <QWidget>

#include "PlotWidget.h"


class ChartWidget : public QWidget {
    Q_OBJECT
    QVBoxLayout* _mainLayout;
    QHBoxLayout* _titlePanel;
    PlotWidget* _plot;

public:
    explicit ChartWidget(QWidget* parent = nullptr);

    void addPlot(PlotWidget* plot);

protected:
    void showEvent(QShowEvent* event) override;

public:
    ChartWidget(const ChartWidget&) = delete;
    ChartWidget(ChartWidget&&) noexcept = delete;
    ChartWidget& operator=(const ChartWidget&) = delete;
    ChartWidget& operator=(ChartWidget&&) noexcept = delete;
};


#endif //DTP_CHARTWIDGET_H
