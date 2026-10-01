#ifndef DTP_PLOTWIDGET_H
#define DTP_PLOTWIDGET_H
#include <QPaintEvent>
#include <QWidget>

#include <QPainter>

namespace plg::kde {

/**
 * Actual plot of chart. Includes Any Axes
 */
class Plot : public QWidget {
    Q_OBJECT
    int _yAxisWidth = 30;
    int _xAxisHeight = 30;

   protected:
    QColor _penColor = QColor(100, 100, 200);
    QColor _brushColor = QColor(26, 5, 163);
    QColor _axisColor = QColor(100, 100, 100);

   public:
    Plot(QWidget* parent = nullptr);
    ~Plot() override = default;

    // reset any plotted data so the widget renders empty, without destroying it
    virtual void clear() = 0;

    virtual void setPen(const QColor& penColor);

    virtual void setBrush(const QColor& penColor);

    virtual void setAxisPen(const QColor& penColor);

   protected:
    QMargins _plotMargin = {30, 5, 5, 30};  // LTRB
    static int axisDigits(double n);
    void drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                           const std::vector<int>& ticks) const;

    void drawHorizontalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                             const std::vector<int>& ticks) const;

   private:
    Plot(const Plot&) = delete;
    Plot(const Plot&&) = delete;
    Plot& operator=(const Plot&) = delete;
    Plot& operator=(const Plot&&) = delete;
};

}  // namespace plg::kde

#endif  // DTP_PLOTWIDGET_H
