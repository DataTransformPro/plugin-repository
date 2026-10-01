#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <memory>

#include "../../../src/chart/core/SeriesSummary.h"

using namespace plg::kde;

TEST_CASE("SeriesSummary aggregate initialization sets all fields", "[SeriesSummary]") {
    SeriesSummary summary{1.0, 99.0, 42.0};

    REQUIRE(summary.min == Catch::Approx(1.0));
    REQUIRE(summary.max == Catch::Approx(99.0));
    REQUIRE(summary.n == Catch::Approx(42.0));
}

TEST_CASE("SeriesSummaryPtr constructed via make_shared sets all fields", "[SeriesSummary]") {
    SeriesSummaryPtr summary = std::make_shared<SeriesSummary>(0.0, 57.0, 5.0);

    REQUIRE(summary->min == Catch::Approx(0.0));
    REQUIRE(summary->max == Catch::Approx(57.0));
    REQUIRE(summary->n == Catch::Approx(5.0));
}
