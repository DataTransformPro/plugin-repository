#include <catch2/catch_test_macros.hpp>

#include <QLabel>

#include "../../../src/chart/core/BarPlot.h"
#include "../../../src/chart/core/ChartWidget.h"

using namespace plg::kde;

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
