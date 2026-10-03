#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "../../../src/chart/core/SeriesSummary.h"

using namespace plg::kde;

TEST_CASE("SeriesSummary aggregate initialization sets all fields", "[SeriesSummary]") {
    SeriesSummary summary{1.0, 99.0, 42};

    REQUIRE(summary.min == Catch::Approx(1.0));
    REQUIRE(summary.max == Catch::Approx(99.0));
    REQUIRE(summary.n == 42);
}
