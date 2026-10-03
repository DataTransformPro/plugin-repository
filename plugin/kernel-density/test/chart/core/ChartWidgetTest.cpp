#include <catch2/catch_test_macros.hpp>

#include <QLabel>
#include <QLayout>
#include <QPointer>
#include <stdexcept>

#include "../../../src/chart/core/BarPlot.h"
#include "../../../src/chart/core/ChartWidget.h"
#include "../../../src/chart/core/CurvedLinePlot.h"

using namespace plg::kde;

namespace {
// true if widget is managed by layout or any of its nested layouts
bool inLayout(QLayout* layout, const QWidget* widget) {
    for (int i = 0; i < layout->count(); ++i) {
        QLayoutItem* item = layout->itemAt(i);
        if (item->widget() == widget || (item->layout() && inLayout(item->layout(), widget))) {
            return true;
        }
    }
    return false;
}
}  // namespace

TEST_CASE("ChartWidget constructor displays the given title", "[ChartWidget]") {
    ChartWidget widget("Sales");

    auto* label = widget.findChild<QLabel*>();
    REQUIRE(label != nullptr);
    REQUIRE(label->text().toStdString() == "Sales");
}

TEST_CASE("ChartWidget setTitle replaces the displayed title", "[ChartWidget]") {
    ChartWidget widget("Old Title");

    widget.setTitle("New Title");

    auto* label = widget.findChild<QLabel*>();
    REQUIRE(label->text().toStdString() == "New Title");
}

TEST_CASE("ChartWidget addPlot reparents the plot under the chart widget", "[ChartWidget]") {
    ChartWidget widget("Chart");
    auto* plot = new BarPlot();

    widget.addPlot(plot);

    REQUIRE(plot->parentWidget() == &widget);
}

TEST_CASE("ChartWidget can be shown without crashing", "[ChartWidget]") {
    ChartWidget widget("Chart");

    widget.show();

    REQUIRE(widget.isVisible());
}

TEST_CASE("ChartWidget addPlot rejects a null plot", "[ChartWidget]") {
    ChartWidget widget("Chart");

    REQUIRE_THROWS_AS(widget.addPlot(nullptr), std::invalid_argument);
    REQUIRE(widget.getPlot() == nullptr);
}

TEST_CASE("ChartWidget addPlot replaces and deletes the current plot", "[ChartWidget]") {
    ChartWidget widget("Chart");
    QPointer<Plot> first = new BarPlot();
    widget.addPlot(first);
    const int layoutItems = widget.layout()->count();

    auto* second = new CurvedLinePlot();
    widget.addPlot(second);

    REQUIRE(first.isNull());
    REQUIRE(widget.getPlot() == second);
    REQUIRE(second->parentWidget() == &widget);
    REQUIRE(widget.findChildren<Plot*>().size() == 1);
    REQUIRE(widget.layout()->count() == layoutItems);
}

TEST_CASE("ChartWidget addPlot of the current plot keeps it", "[ChartWidget]") {
    ChartWidget widget("Chart");
    QPointer<Plot> plot = new BarPlot();
    widget.addPlot(plot);
    const int layoutItems = widget.layout()->count();

    widget.addPlot(plot);

    REQUIRE_FALSE(plot.isNull());
    REQUIRE(widget.getPlot() == plot);
    REQUIRE(widget.findChildren<Plot*>().size() == 1);
    REQUIRE(widget.layout()->count() == layoutItems);
}

TEST_CASE("ChartWidget getPlot is null and clearPlot is safe after the plot is deleted elsewhere", "[ChartWidget]") {
    ChartWidget widget("Chart");
    auto* plot = new BarPlot();
    widget.addPlot(plot);

    delete plot;

    REQUIRE(widget.getPlot() == nullptr);
    REQUIRE_NOTHROW(widget.clearPlot());
}

TEST_CASE("ChartWidget addPlot lays out a new plot after the old one was deleted elsewhere", "[ChartWidget]") {
    ChartWidget widget("Chart");
    widget.addPlot(new BarPlot());
    const int layoutItems = widget.layout()->count();
    delete widget.getPlot();

    auto* second = new CurvedLinePlot();
    widget.addPlot(second);

    REQUIRE(widget.layout()->count() == layoutItems);
    REQUIRE(inLayout(widget.layout(), second));
}

TEST_CASE("ChartWidget addPlot lays out a new plot after the old one was moved out of its layout", "[ChartWidget]") {
    ChartWidget widget("Chart");
    QWidget elsewhere;
    QPointer<Plot> first = new BarPlot();
    widget.addPlot(first);
    first->setParent(&elsewhere);

    auto* second = new CurvedLinePlot();
    widget.addPlot(second);

    REQUIRE(first.isNull());
    REQUIRE(widget.getPlot() == second);
    REQUIRE(inLayout(widget.layout(), second));
}
