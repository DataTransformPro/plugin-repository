#include <catch2/catch_test_macros.hpp>

#include <QPixmap>
#include <stdexcept>

#include "../../../src/chart/core/BarPlot.h"
#include "../../../src/chart/core/DataSeries.h"

using namespace plg::kde;

TEST_CASE("BarPlot addDataSeries accepts labels and data of matching size", "[BarPlot]") {
    BarPlot plot;
    std::vector<std::string> labels = {"Tom", "Adam", "Paul"};
    DataSeriesPtr series = std::make_shared<DataSeries<int>>(std::vector{22, 23, 25});

    REQUIRE_NOTHROW(plot.addDataSeries(labels, series));
}

TEST_CASE("BarPlot addDataSeries rejects labels and data of different sizes", "[BarPlot]") {
    BarPlot plot;
    std::vector<std::string> labels = {"Tom", "Adam"};
    DataSeriesPtr series = std::make_shared<DataSeries<int>>(std::vector{22, 23, 25});

    REQUIRE_THROWS_AS(plot.addDataSeries(labels, series), std::invalid_argument);
}

TEST_CASE("BarPlot renders without crashing when no data has been added", "[BarPlot]") {
    BarPlot plot;
    plot.resize(400, 300);

    QPixmap pixmap(plot.size());
    REQUIRE_NOTHROW(plot.render(&pixmap));
}

TEST_CASE("BarPlot renders without crashing once data has been added", "[BarPlot]") {
    BarPlot plot;
    plot.resize(400, 300);
    std::vector<std::string> labels = {"Tom", "Adam", "Paul"};
    DataSeriesPtr series = std::make_shared<DataSeries<int>>(std::vector{22, 23, 25});
    plot.addDataSeries(labels, series);

    QPixmap pixmap(plot.size());
    REQUIRE_NOTHROW(plot.render(&pixmap));
}

TEST_CASE("BarPlot renders without crashing when the data series is empty", "[BarPlot]") {
    BarPlot plot;
    plot.resize(400, 300);
    DataSeriesPtr series = std::make_shared<DataSeries<int>>(std::vector<int>{});
    plot.addDataSeries({}, series);

    QPixmap pixmap(plot.size());
    REQUIRE_NOTHROW(plot.render(&pixmap));
}

TEST_CASE("BarPlot clear renders the same as a plot with no data", "[BarPlot]") {
    BarPlot emptyPlot;
    emptyPlot.resize(400, 300);
    QPixmap expected(emptyPlot.size());
    expected.fill(Qt::white);
    emptyPlot.render(&expected);

    BarPlot plot;
    plot.resize(400, 300);
    plot.addDataSeries({"Tom", "Adam", "Paul"}, std::make_shared<DataSeries<int>>(std::vector{22, 23, 25}));
    plot.clear();
    QPixmap actual(plot.size());
    actual.fill(Qt::white);
    plot.render(&actual);

    REQUIRE(actual.toImage() == expected.toImage());
}

TEST_CASE("BarPlot clear leaves the caller's data series intact", "[BarPlot]") {
    BarPlot plot;
    DataSeriesIntPtr series = std::make_shared<DataSeries<int>>(std::vector{22, 23, 25});
    plot.addDataSeries({"Tom", "Adam", "Paul"}, series);

    plot.clear();

    REQUIRE(series->size() == 3);
}

TEST_CASE("BarPlot renders without crashing when the shared series grows after it was added", "[BarPlot]") {
    BarPlot plot;
    plot.resize(400, 300);
    DataSeriesIntPtr series = std::make_shared<DataSeries<int>>(std::vector{22, 23, 25});
    plot.addDataSeries({"Tom", "Adam", "Paul"}, series);
    series->add(30);

    QPixmap pixmap(plot.size());
    REQUIRE_NOTHROW(plot.render(&pixmap));
}
