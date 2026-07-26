#ifndef DTP_CHARTWIDGET_H
#define DTP_CHARTWIDGET_H
#include <qboxlayout.h>

#include <QLabel>
#include <QWidget>

#include "Axis.h"
#include "DataSeries.h"
#include "PlotType.h"
#include "PlotWidget.h"

class ChartWidget : public QWidget {
    Q_OBJECT
    QVBoxLayout* _mainLayout;
    QHBoxLayout* _titlePanel;
    PlotWidget* _plot = nullptr;
    QLabel* _titleLabel = nullptr;

   public:
    explicit ChartWidget(const std::string& title, QWidget* parent = nullptr);
    ~ChartWidget() override = default;

    void addPlot(PlotWidget* plot);

    void addDataSeries(AxisType axis, const std::vector<std::string>& labels,
                       const DataSeriesPtr& series) const;

    void addDataSeries(AxisType axis, const DataSeriesPtr& series) const;

    void setTitle(const std::string& title) const;

   protected:
    void showEvent(QShowEvent* event) override;

   public:
    ChartWidget(const ChartWidget&) = delete;
    ChartWidget(ChartWidget&&) noexcept = delete;
    ChartWidget& operator=(const ChartWidget&) = delete;
    ChartWidget& operator=(ChartWidget&&) noexcept = delete;
};

#endif  // DTP_CHARTWIDGET_H
