#include <QtTest/qtestcase.h>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "Axis.h"
#include "catch2/matchers/catch_matchers.hpp"

TEST_CASE("axis - more than 1", "[Axis]") {
    QLineF line;
    // line is 1000 pixels long
    line.setP1(QPointF(0, 0));
    int lineEnd = 1000;
    line.setP2(QPointF(lineEnd, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 57, 5);
    Axis ax(&line, s);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ticks.size() == ax.tickCount());
    REQUIRE(ax.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
    REQUIRE(ticks[ticks.size() - 1] == 990);
    REQUIRE(ticks[ticks.size() - 1] < lineEnd);  // last tick close to end of line
}

TEST_CASE("axis - small doubles", "[Axis]") {
    QLineF line;
    // line is 1000 pixels long
    line.setP1(QPointF(0, 0));
    int lineEnd = 1000;
    line.setP2(QPointF(lineEnd, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 0.76, 23);
    Axis ax(&line, s);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ticks.size() == ax.tickCount());
    REQUIRE(ax.pixelsPerUnit() == 1237.5);
    REQUIRE(ticks[0] == 124);
    REQUIRE(ticks[ticks.size() - 1] == lineEnd - 10);
    REQUIRE(ticks[ticks.size() - 1] < lineEnd);  // last tick close to end of line
}
