#include <catch2/catch_test_macros.hpp>
#include "catch2/matchers/catch_matchers.hpp"
#include <QtTest/qtestcase.h>
#include "Axis.h"

// TEST_CASE("axis - more than 1", "[Axis]"){
//     QLineF line;
//     // line is 1000 pixels long
//     line.setP1(QPointF(0, 0));
//     int lineEnd = 1000;
//     line.setP2(QPointF(lineEnd, 0));
//     SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 57, 5);
//     Axis ax(&line, s);
//
//     std::vector<int> ticks = ax.ticks();
//     REQUIRE(ticks.size() == ax.tickCount());
//     REQUIRE(ax.pixelsPerUnit() == 16);
//     REQUIRE(ticks[0] == 160);
//     REQUIRE(ticks[ticks.size()-1] == 960);
//     REQUIRE(ticks[ticks.size()-1] < lineEnd); //last tick close to end of line
// }

TEST_CASE("axis - small doubles", "[Axis]"){
    QLineF line;
    // line is 1000 pixels long
    line.setP1(QPointF(0, 0));
    int lineEnd = 1000;
    line.setP2(QPointF(lineEnd, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 0.76, 23);
    Axis ax(&line, s);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ticks.size() == ax.tickCount());
    REQUIRE(ax.pixelsPerUnit() == 358);
    REQUIRE(ticks[0] == 35);
    REQUIRE(ticks[ticks.size()-1] == 250);
    REQUIRE(ticks[ticks.size()-1] < lineEnd); //last tick close to end of line
}

