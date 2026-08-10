#ifndef DTP_PLOTWIDGET_H
#define DTP_PLOTWIDGET_H
#include <QPaintEvent>
#include <QWidget>

#include <QPainter>

/**
 * Actual plot of chart. Includes Any Axes
 */
class Plot : public QWidget {
    Q_OBJECT
    int _yAxisWidth = 30;
    int _xAxisHeight = 30;

   public:
    Plot(QWidget* parent = nullptr);
    ~Plot() override = default;

    // reset any plotted data so the widget renders empty, without destroying it
    virtual void clear() = 0;

   protected:
    QMargins _plotMargin = {30, 5, 5, 30};  // LTRB
    static int axisDigits(double n);
    static void drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits,
                                  const QLineF& line, const std::vector<int>& ticks);

    static void drawHorizontalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits,
                                    const QLineF& line, const std::vector<int>& ticks);

   private:
    Plot(const Plot&) = delete;
    Plot(const Plot&&) = delete;
    Plot& operator=(const Plot&) = delete;
    Plot& operator=(const Plot&&) = delete;
};

#endif  // DTP_PLOTWIDGET_H
