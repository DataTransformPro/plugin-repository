#ifndef DTP_CHARTWIDGET_H
#define DTP_CHARTWIDGET_H
#include <QBoxLayout>

#include <QLabel>
#include <QPointer>
#include <QWidget>

#include "Plot.h"

namespace plg::kde {

class ChartWidget : public QWidget {
    Q_OBJECT
    QVBoxLayout* _mainLayout = nullptr;
    QHBoxLayout* _plotLayout = nullptr;  // created by the first addPlot()
    QPointer<Plot> _plot;                // null if the plot is deleted by anything other than this widget
    QLabel* _titleLabel = nullptr;

   public:
    explicit ChartWidget(const QString& title, QWidget* parent = nullptr);
    ~ChartWidget() override = default;

    // takes ownership of plot, replacing (and deleting) any current plot
    void addPlot(Plot* plot);

    void setTitle(const QString& title);

    Plot* getPlot() const {
        return _plot;
    }

    void clearPlot();

    ChartWidget(const ChartWidget&) = delete;

    ChartWidget(ChartWidget&&) = delete;

    ChartWidget& operator=(const ChartWidget&) = delete;

    ChartWidget& operator=(ChartWidget&&) = delete;
};

}  // namespace plg::kde

#endif  // DTP_CHARTWIDGET_H
