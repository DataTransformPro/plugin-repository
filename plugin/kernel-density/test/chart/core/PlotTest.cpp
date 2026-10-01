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
