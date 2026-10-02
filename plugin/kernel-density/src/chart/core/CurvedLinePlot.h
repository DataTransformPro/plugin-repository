#ifndef DTP_CURVEDLINEPLOT_H
#define DTP_CURVEDLINEPLOT_H
#include "DataSeries.h"
#include "DualAxisPlot.h"

namespace plg::kde {

class CurvedLinePlot : public DualAxisPlot {
   public:
    explicit CurvedLinePlot(QWidget* parent = nullptr);

    ~CurvedLinePlot() override = default;

    // replaces both series together, validating them against each other rather
    // than against any previously held series
    void setData(const DataSeriesPtr& xSeries, const DataSeriesPtr& ySeries);

    CurvedLinePlot(const CurvedLinePlot&) = delete;

    CurvedLinePlot(CurvedLinePlot&&) noexcept = delete;

    CurvedLinePlot& operator=(const CurvedLinePlot&) = delete;

    CurvedLinePlot& operator=(CurvedLinePlot&&) noexcept = delete;

   protected:
    void paintEvent(QPaintEvent* event) override;

   private:
    void drawCurve(QPainter& painter, const QLineF& xLine) const;
};

}  // namespace plg::kde

#endif  // DTP_CURVEDLINEPLOT_H
