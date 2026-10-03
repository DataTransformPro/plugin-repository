#include <QStringList>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <limits>

#include "../../../src/chart/core/Axis.h"
#include "catch2/matchers/catch_matchers.hpp"

using namespace plg::kde;

TEST_CASE("axis - more than 1", "[Axis]") {
    QLineF line;
    // line is 1000 pixels long
    line.setP1(QPointF(0, 0));
    int lineEnd = 1000;
    line.setP2(QPointF(lineEnd, 0));
    SeriesSummary s{0, 57, 5};
    Axis ax(line, s);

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
    SeriesSummary s{0, 0.76, 23};
    Axis ax(line, s);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ticks.size() == ax.tickCount());
    REQUIRE(ax.pixelsPerUnit() == Catch::Approx(1237.5));
    REQUIRE(ticks[0] == 124);
    REQUIRE(ticks[ticks.size() - 1] == lineEnd - 10);
    REQUIRE(ticks[ticks.size() - 1] < lineEnd);  // last tick close to end of line
}

TEST_CASE("axis - prefers a finer nice step over padding out a small range", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    // a decade-based gap of 10 would only need 2 ticks to cover 15 (below the
    // minimum of 3), so a finer nice step (5) should be chosen instead of
    // forcing 4 ticks at gap 10 (which would overshoot to 40)
    SeriesSummary s{0, 15, 4};
    Axis ax(line, s);

    std::vector<int> ticks = ax.ticks();
    std::vector<double> values = ax.tickValues();
    std::vector<double> expected = {5, 10, 15};
    REQUIRE(values.size() == expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        REQUIRE(values[i] == Catch::Approx(expected[i]));
    }
    REQUIRE(ticks.size() == 3);
    REQUIRE(ax.tickCount() == 3);
}

TEST_CASE("axis - a max sitting exactly on a decade boundary does not overshoot the top tick", "[Axis]") {
    // regression test: max == 10 previously produced a decade-based gap of 10,
    // which only needs 1 tick to reach 10 - triggering the minimum-tick clamp
    // and pushing the top tick out to 40, four times the actual data range
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{1, 10, 10};
    Axis ax(line, s);

    std::vector<double> values = ax.tickValues();
    REQUIRE(values.back() == Catch::Approx(10.0));
}

TEST_CASE("axis - totalTicks still clamps to a minimum of 4 for a degenerate zero-span series", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    // every value identical and non-positive, so baseline() == min == max and
    // the span is exactly 0 - no nice step can produce a real tick count, so
    // totalTicks() falls back to its minimum-of-4 clamp
    SeriesSummary s{-5, -5, 3};

    Axis zeroBaseline(line, s);
    REQUIRE(zeroBaseline.ticks().size() == 4);

    Axis minBaseline(line, s);
    minBaseline.setIncludeZeroBaseline(false);
    REQUIRE(minBaseline.ticks().size() == 5);  // 4 ticks plus the baseline tick at pixel 0
}

TEST_CASE("axis - tickValues returns round-number data-space values", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{0, 57, 5};
    Axis ax(line, s);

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
    SeriesSummary s{0, 57, 5};
    Axis ax(line, s);

    REQUIRE(ax.tickDecimalPlaces() == 0);
}

TEST_CASE("axis - tickDecimalPlaces reflects the fractional tick step", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{0, 0.76, 23};
    Axis ax(line, s);

    REQUIRE(ax.tickDecimalPlaces() == 1);
}

TEST_CASE("axis - tickDecimalPlaces keeps the half-step labels of a 0..1.5 span distinct", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{0, 1.5, 5};
    Axis ax(line, s);

    // tick step is 0.5, so labels need one decimal place: rounding -log10(0.5)
    // gives 0 places, rendering 0.5/1.0/1.5 as "1"/"1"/"2"
    CHECK(ax.tickDecimalPlaces() == 1);

    std::vector<double> values = ax.tickValues();
    QStringList labels;
    for (double v : values) {
        labels << QString::number(v, 'f', ax.tickDecimalPlaces());
    }
    REQUIRE(labels.join(" ").toStdString() == "0.5 1.0 1.5");
}

TEST_CASE("axis - tickDecimalPlaces counts both decimals of a 0.05 half-step", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{0, 0.15, 5};
    Axis ax(line, s);

    // tick step is 0.05: rounding -log10(0.05) gives 1 place, rendering 0.05/0.10/0.15
    // with duplicated labels
    REQUIRE(ax.tickDecimalPlaces() == 2);
}

TEST_CASE("axis - default constructed axis reports no ticks", "[Axis]") {
    Axis ax;

    REQUIRE(ax.tickCount() == 0);
}

TEST_CASE("axis - default constructed axis is safe to query without a summary", "[Axis]") {
    Axis ax;

    REQUIRE(ax.ticks().empty());
    REQUIRE(ax.tickValues().empty());
    REQUIRE(ax.toPixelOffset(5.0) == Catch::Approx(0.0));
    REQUIRE(ax.tickDecimalPlaces() == 0);
}

TEST_CASE("axis - setLine and setSummary reconfigure an existing axis", "[Axis]") {
    QLineF shortLine;
    shortLine.setP1(QPointF(0, 0));
    shortLine.setP2(QPointF(100, 0));
    SeriesSummary smallSummary{0, 0.76, 23};
    Axis ax(shortLine, smallSummary);

    QLineF longLine;
    longLine.setP1(QPointF(0, 0));
    longLine.setP2(QPointF(1000, 0));
    SeriesSummary largeSummary{0, 57, 5};
    ax.setLine(longLine);
    ax.setSummary(largeSummary);

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ax.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
}

TEST_CASE("axis - keeps its own copy of the line, unaffected by later changes to the caller's line", "[Axis]") {
    SeriesSummary s{0, 57, 5};
    Axis ax;
    {
        QLineF line(QPointF(0, 0), QPointF(1000, 0));
        ax.setLine(line);
        ax.setSummary(s);
        line.setP2(QPointF(100, 0));
    }  // line is out of scope here, as in each plot's paintEvent

    std::vector<int> ticks = ax.ticks();
    REQUIRE(ax.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
}

TEST_CASE("axis - move construction preserves behaviour of the source axis", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{0, 57, 5};
    Axis original(line, s);

    Axis moved(std::move(original));

    std::vector<int> ticks = moved.ticks();
    REQUIRE(moved.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
}

TEST_CASE("axis - setIncludeZeroBaseline(false) starts the axis, and its lowest tick, at the series minimum", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{40, 57, 5};
    Axis ax(line, s);
    ax.setIncludeZeroBaseline(false);

    std::vector<int> ticks = ax.ticks();
    std::vector<double> values = ax.tickValues();

    REQUIRE(ticks.front() == 0);
    REQUIRE(values.front() == Catch::Approx(40.0));
    REQUIRE(ax.toPixelOffset(40.0) == Catch::Approx(0.0));
}

TEST_CASE("axis - setIncludeZeroBaseline(false) with a non-round minimum puts ticks on multiples of the tick step", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    // regression test: ticks used to sit at min + i * gap (-3.27, -2.27, ...),
    // so their labels ("-3", "-2", ...) misstated their positions
    SeriesSummary s{-3.27, 3.5, 5};
    Axis ax(line, s);
    ax.setIncludeZeroBaseline(false);

    std::vector<int> ticks = ax.ticks();
    std::vector<double> values = ax.tickValues();
    std::vector<double> expected = {-3, -2, -1, 0, 1, 2, 3};
    REQUIRE(values.size() == expected.size());
    REQUIRE(ticks.size() == values.size());
    REQUIRE(ax.tickCount() == values.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        REQUIRE(values[i] == Catch::Approx(expected[i]).margin(1e-9));
        REQUIRE(ticks[i] == static_cast<int>(std::round(ax.toPixelOffset(expected[i]))));
    }
    REQUIRE(ticks.front() > 0);  // -3.27 itself sits at pixel 0, unlabelled
}

TEST_CASE("axis - move assignment preserves behaviour of the source axis", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    SeriesSummary s{0, 57, 5};
    Axis original(line, s);
    Axis target;

    target = std::move(original);

    std::vector<int> ticks = target.ticks();
    REQUIRE(target.pixelsPerUnit() == Catch::Approx(16.5));
    REQUIRE(ticks[0] == 165);
}

TEST_CASE("axis - an empty series summary falls back to the minimum tick count", "[Axis]") {
    QLineF line;
    line.setP1(QPointF(0, 0));
    line.setP2(QPointF(1000, 0));
    // what DataSeries::summary() returns for an empty series
    SeriesSummary s{(std::numeric_limits<double>::max)(), std::numeric_limits<double>::lowest(), 0};

    Axis zeroBaseline(line, s);
    REQUIRE(zeroBaseline.ticks().size() == 4);

    Axis minBaseline(line, s);
    minBaseline.setIncludeZeroBaseline(false);
    REQUIRE(minBaseline.ticks().size() == 5);  // 4 ticks plus the baseline tick at pixel 0
}
