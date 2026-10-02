#include <catch2/catch_test_macros.hpp>

#include "../../../src/chart/core/Plot.h"

using namespace plg::kde;

namespace {
// axisDigits() is protected, so expose it through a subclass for direct testing.
class TestablePlot : public Plot {
   public:
    explicit TestablePlot(QWidget* parent = nullptr) : Plot(parent) {
    }

    static int callAxisDigits(double n) {
        return axisDigits(n);
    }

    static int callAxisDigits(double min, double max) {
        return axisDigits(min, max);
    }

    void clear() override {
    }
};
}  // namespace

TEST_CASE("Plot can be constructed as a QWidget", "[Plot]") {
    TestablePlot plot;
    REQUIRE(plot.isWidgetType());
}

TEST_CASE("axisDigits returns 1 for single-digit values", "[Plot]") {
    REQUIRE(TestablePlot::callAxisDigits(1) == 1);
    REQUIRE(TestablePlot::callAxisDigits(9) == 1);
    REQUIRE(TestablePlot::callAxisDigits(9.99) == 1);
}

TEST_CASE("axisDigits returns digit count for multi-digit values", "[Plot]") {
    REQUIRE(TestablePlot::callAxisDigits(10) == 2);
    REQUIRE(TestablePlot::callAxisDigits(57) == 2);
    REQUIRE(TestablePlot::callAxisDigits(99) == 2);
    REQUIRE(TestablePlot::callAxisDigits(100) == 3);
    REQUIRE(TestablePlot::callAxisDigits(999) == 3);
    REQUIRE(TestablePlot::callAxisDigits(1000) == 4);
}

TEST_CASE("axisDigits returns places right of the decimal point for values under 1", "[Plot]") {
    REQUIRE(TestablePlot::callAxisDigits(0.5) == 2);
    REQUIRE(TestablePlot::callAxisDigits(0.76) == 2);
    REQUIRE(TestablePlot::callAxisDigits(0.05) == 3);
}

TEST_CASE("axisDigits for a range sizes from the larger magnitude", "[Plot]") {
    REQUIRE(TestablePlot::callAxisDigits(0, 57) == 2);
    REQUIRE(TestablePlot::callAxisDigits(3, 1000) == 4);
}

TEST_CASE("axisDigits for a range adds one for a negative minimum", "[Plot]") {
    REQUIRE(TestablePlot::callAxisDigits(-1000, 5) == 5);
    REQUIRE(TestablePlot::callAxisDigits(-10, -1) == 3);
    REQUIRE(TestablePlot::callAxisDigits(-1, 500) == 4);
}
