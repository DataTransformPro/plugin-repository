#ifndef DTP_SCATTERPLOT_H
#define DTP_SCATTERPLOT_H
#include "DualAxisPlot.h"

namespace plg::kde {

class ScatterPlot : public DualAxisPlot {
    Q_OBJECT
   public:
    explicit ScatterPlot(QWidget* parent = nullptr);
    ~ScatterPlot() override = default;

    ScatterPlot(const ScatterPlot&) = delete;
    ScatterPlot(ScatterPlot&&) = delete;
    ScatterPlot& operator=(const ScatterPlot&) = delete;
    ScatterPlot& operator=(ScatterPlot&&) = delete;

   protected:
    void paintEvent(QPaintEvent* event) override;
};

}  // namespace plg::kde

#endif  // DTP_SCATTERPLOT_H
