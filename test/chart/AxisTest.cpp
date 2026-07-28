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

TEST_CASE("axis - total ticks clamped to a minimum of 4", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    // max/tickGap = 15/10 = 1.5, so ceil() would give 2 ticks without clamping
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 15, 4);
    Axis ax(&line, s);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ticks.size() == 4);
    REQUIRE(ax.tickCount() == 4);
}

TEST_CASE("axis - tickValues returns round-number data-space values", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 57, 5);
    Axis ax(&line, s);

    std::vector<double> values = ax.tickValues();
    std::vector<double> expected = {10, 20, 30, 40, 50, 60};
    REQUIRE(values.size() == expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        REQUIRE(values[i] == Catch::Approx(expected[i]));
    }
}

TEST_CASE("axis - tickDecimalPlaces is 0 when the tick step is a whole number", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 57, 5);
    Axis ax(&line, s);

    REQUIRE(ax.tickDecimalPlaces() == 0);
}

TEST_CASE("axis - tickDecimalPlaces reflects the fractional tick step", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 0.76, 23);
    Axis ax(&line, s);

    REQUIRE(ax.tickDecimalPlaces() == 1);
}

TEST_CASE("axis - default constructed axis reports no ticks until ticks() is called", "[Axis]") {
    Axis ax;

    REQUIRE(ax.tickCount() == -1);
}

TEST_CASE("axis - setLine and setSummary reconfigure an existing axis", "[Axis]") {
    QLineF shortLine;
    shortLine.setP1(QPointF(0, 0));
    shortLine.setP2(QPointF(100, 0));
    SeriesSummaryPtr smallSummary = std::make_shared<SeriesSummary>(0, 0.76, 23);
    Axis ax(&shortLine, smallSummary);

    QLineF longLine;
    longLine.setP1(QPointF(0, 0));
    longLine.setP2(QPointF(1000, 0));
    SeriesSummaryPtr largeSummary = std::make_shared<SeriesSummary>(0, 57, 5);
    ax.setLine(&longLine);
    ax.setSummary(largeSummary);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ax.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
}

TEST_CASE("axis - move construction preserves behaviour of the source axis", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 57, 5);
    Axis original(&line, s);

    Axis moved(std::move(original));

    std::vector<int> ticks = moved.ticks();
    REQUIRE(moved.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
}

TEST_CASE("axis - move assignment preserves behaviour of the source axis", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummaryPtr s = std::make_shared<SeriesSummary>(0, 57, 5);
    Axis original(&line, s);
    Axis target;

    target = std::move(original);

    std::vector<int> ticks = target.ticks();
    REQUIRE(target.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
}
