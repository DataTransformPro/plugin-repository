#ifndef DTP_PLOT_H
#define DTP_PLOT_H
#include <QPaintEvent>
#include <QWidget>

#include <QLoggingCategory>
#include <QPainter>
#include <vector>

#include "Axis.h"

namespace plg::kde {

Q_DECLARE_LOGGING_CATEGORY(LC_KDE_CHART)

/**
 * Actual plot of chart. Includes Any Axes
 */
class Plot : public QWidget {
    Q_OBJECT

    // private so subclasses change them only through the setters, which also repaint
    QColor _penColor = QColor(100, 100, 200);
    QColor _brushColor = QColor(26, 5, 163);
    QColor _axisColor = QColor(100, 100, 100);
    QMargins _plotMargin = {30, 5, 5, 30};  // LTRB

   public:
    explicit Plot(QWidget* parent = nullptr);
    ~Plot() override = default;

    // reset any plotted data so the widget renders empty, without destroying it
    virtual void clear() = 0;

    void setPen(const QColor& penColor);

    void setBrush(const QColor& brushColor);

    void setAxisPen(const QColor& penColor);

    Plot(const Plot&) = delete;

    Plot& operator=(const Plot&) = delete;

   protected:
    const QColor& penColor() const {
        return _penColor;
    }

    const QColor& brushColor() const {
        return _brushColor;
    }

    const QColor& axisColor() const {
        return _axisColor;
    }

    const QMargins& plotMargin() const {
        return _plotMargin;
    }

    // extra left margin per y-axis label digit
    static constexpr int Y_AXIS_MARGIN_PER_DIGIT = 5;
    static int axisDigits(double n);
    // label width in characters for a range: digits of the larger magnitude, plus one for a minus sign
    static int axisDigits(double min, double max);
    // lays out, draws and ticks the y axis on the left of the plot for the given summary;
    // returns the axis line, whose x position depends on the width of the tick labels
    QLineF layoutYAxis(QPainter& painter, Axis& yAxis, const SeriesSummary& ySummary) const;
    void drawVerticalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                           const std::vector<int>& ticks) const;

    void drawHorizontalTicks(QPainter& painter, const std::vector<double>& tickValues, int decimalPlaces, int digits, const QLineF& line,
                             const std::vector<int>& ticks) const;
};

}  // namespace plg::kde

#endif  // DTP_PLOT_H
