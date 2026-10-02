#include <catch2/catch_test_macros.hpp>

#include <QPixmap>
#include <stdexcept>

#include "../../../src/chart/core/CurvedLinePlot.h"
#include "../../../src/chart/core/DataSeries.h"

using namespace plg::kde;

namespace {
QImage renderPlot(CurvedLinePlot& plot) {
    plot.resize(400, 300);
    QPixmap pixmap(plot.size());
    pixmap.fill(Qt::white);
    plot.render(&pixmap);
    return pixmap.toImage();
}

DataSeriesPtr series(std::vector<double> values) {
    return std::make_shared<DataSeries<double>>(std::move(values));
}
}  // namespace

TEST_CASE("CurvedLinePlot setData rejects X and Y series of different sizes", "[CurvedLinePlot]") {
    CurvedLinePlot plot;

    REQUIRE_THROWS_AS(plot.setData(series({1, 2, 3}), series({1, 2})), std::invalid_argument);
}

TEST_CASE("CurvedLinePlot renders without crashing when no data has been set", "[CurvedLinePlot]") {
    CurvedLinePlot plot;

    REQUIRE_NOTHROW(renderPlot(plot));
}

TEST_CASE("CurvedLinePlot renders without crashing with 0, 1, 2 and many points", "[CurvedLinePlot]") {
    for (int count : {0, 1, 2, 50}) {
        INFO("points: " << count);
        std::vector<double> x;
        std::vector<double> y;
        for (int i = 0; i < count; ++i) {
            x.push_back(i);
            y.push_back((i * 7) % 5);
        }
        CurvedLinePlot plot;
        plot.setData(series(x), series(y));

        REQUIRE_NOTHROW(renderPlot(plot));
    }
}

TEST_CASE("CurvedLinePlot renders without crashing with unsorted and duplicate X values", "[CurvedLinePlot]") {
    CurvedLinePlot plot;
    plot.setData(series({5, 1, 3, 3, 2}), series({1, 4, 2, 6, 3}));

    REQUIRE_NOTHROW(renderPlot(plot));
}

TEST_CASE("CurvedLinePlot renders without crashing when every Y value is equal", "[CurvedLinePlot]") {
    CurvedLinePlot plot;
    plot.setData(series({1, 2, 3}), series({4, 4, 4}));

    REQUIRE_NOTHROW(renderPlot(plot));
}

TEST_CASE("CurvedLinePlot draws something once data is set", "[CurvedLinePlot]") {
    CurvedLinePlot emptyPlot;
    CurvedLinePlot plot;
    plot.setData(series({1, 2, 3, 4}), series({1, 3, 2, 4}));

    REQUIRE(renderPlot(plot) != renderPlot(emptyPlot));
}

TEST_CASE("CurvedLinePlot clear renders the same as a plot with no data", "[CurvedLinePlot]") {
    CurvedLinePlot emptyPlot;
    CurvedLinePlot plot;
    plot.setData(series({1, 2, 3, 4}), series({1, 3, 2, 4}));

    plot.clear();

    REQUIRE(renderPlot(plot) == renderPlot(emptyPlot));
}
