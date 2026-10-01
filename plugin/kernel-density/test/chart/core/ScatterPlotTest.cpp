#include <catch2/catch_test_macros.hpp>

#include <QPixmap>
#include <stdexcept>

#include "../../../src/chart/core/DataSeries.h"
#include "../../../src/chart/core/ScatterPlot.h"

using namespace plg::kde;

TEST_CASE("ScatterPlot addDataSeries accepts equal-size X and Y series", "[ScatterPlot]") {
    ScatterPlot plot;
    DataSeriesPtr x = std::make_shared<DataSeries<int>>(std::vector{1, 2, 3});
    DataSeriesPtr y = std::make_shared<DataSeries<int>>(std::vector{4, 5, 6});

    REQUIRE_NOTHROW(plot.addDataSeries(AxisType::X, x));
    REQUIRE_NOTHROW(plot.addDataSeries(AxisType::Y, y));
}

TEST_CASE("ScatterPlot addDataSeries accepts a series on just one axis", "[ScatterPlot]") {
    ScatterPlot plot;
    DataSeriesPtr x = std::make_shared<DataSeries<int>>(std::vector{1, 2, 3});

    REQUIRE_NOTHROW(plot.addDataSeries(AxisType::X, x));
}

TEST_CASE("ScatterPlot rejects a Y series sized differently to X series", "[ScatterPlot]") {
    ScatterPlot plot;
    DataSeriesPtr x = std::make_shared<DataSeries<int>>(std::vector{1, 2, 3});
    DataSeriesPtr y = std::make_shared<DataSeries<int>>(std::vector{4, 5});
    plot.addDataSeries(AxisType::X, x);

    REQUIRE_THROWS_AS(plot.addDataSeries(AxisType::Y, y), std::invalid_argument);
}

TEST_CASE("ScatterPlot renders without crashing when no data has been added", "[ScatterPlot]") {
    ScatterPlot plot;
    plot.resize(400, 300);

    QPixmap pixmap(plot.size());
    REQUIRE_NOTHROW(plot.render(&pixmap));
}

TEST_CASE("ScatterPlot renders without crashing when only one axis has data", "[ScatterPlot]") {
    ScatterPlot plot;
    plot.resize(400, 300);
    DataSeriesPtr x = std::make_shared<DataSeries<int>>(std::vector{1, 2, 3});
    plot.addDataSeries(AxisType::X, x);

    QPixmap pixmap(plot.size());
    REQUIRE_NOTHROW(plot.render(&pixmap));
}

TEST_CASE("ScatterPlot renders without crashing once both series have data", "[ScatterPlot]") {
    ScatterPlot plot;
    plot.resize(400, 300);
    DataSeriesPtr x = std::make_shared<DataSeries<int>>(std::vector{7, 17, 25});
    DataSeriesPtr y = std::make_shared<DataSeries<int>>(std::vector{15, 27, 57});
    plot.addDataSeries(AxisType::X, x);
    plot.addDataSeries(AxisType::Y, y);

    QPixmap pixmap(plot.size());
    REQUIRE_NOTHROW(plot.render(&pixmap));
}
