#include <catch2/catch_test_macros.hpp>
#include "catch2/matchers/catch_matchers.hpp"
#include <QtTest/qtestcase.h>
#include "Axis.h"

TEST_CASE("axis - basic", "[Axis]"){
    QLineF line;
    // line is 1000 pixels long
    line.setP1(QPointF(0, 0));
    int lineEnd = 1000;
    line.setP2(QPointF(lineEnd, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 50, 5);
    Axis ax(&line, s);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ticks.size() == ax.tickCount());
    REQUIRE(ax.pixelsPerUnit() == 19);
    REQUIRE(ticks[0] == 198);
    REQUIRE(ticks[ticks.size()-1] == 990);
    REQUIRE(ticks[ticks.size()-1] < lineEnd); //last tick close to end of line
}

TEST_CASE("axis - more", "[Axis]"){
    REQUIRE(1 ==1);

    //TODO line P1 != 0,0???
}
