#ifndef DTP_CHARTWIDGET_H
#define DTP_CHARTWIDGET_H
#include <qboxlayout.h>

#include <QLabel>
#include <QWidget>

#include "Plot.h"

namespace plg::kde {

class ChartWidget : public QWidget {
    Q_OBJECT
    QVBoxLayout* _mainLayout;
    QHBoxLayout* _titlePanel;
    Plot* _plot = nullptr;
    QLabel* _titleLabel = nullptr;

   public:
    explicit ChartWidget(const std::string& title, QWidget* parent = nullptr);
    ~ChartWidget() override = default;

    void addPlot(Plot* plot);

    void setTitle(const std::string& title) const;

    Plot* getPlot() const {
        return _plot;
    }

    void clearPlot() const;

   protected:
    void showEvent(QShowEvent* event) override;

   public:
    ChartWidget(const ChartWidget&) = delete;
    ChartWidget(ChartWidget&&) noexcept = delete;
    ChartWidget& operator=(const ChartWidget&) = delete;
    ChartWidget& operator=(ChartWidget&&) noexcept = delete;
};

}  // namespace plg::kde

#endif  // DTP_CHARTWIDGET_H
