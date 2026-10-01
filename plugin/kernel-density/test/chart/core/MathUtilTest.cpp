#include <QtTest/qtestcase.h>

#include <catch2/catch_test_macros.hpp>

#include "../../../src/chart/core/MathUtil.h"
#include "catch2/catch_approx.hpp"
#include "catch2/matchers/catch_matchers.hpp"

using namespace plg::kde;

using Catch::Approx;

TEST_CASE("roundUpToPowerOf10 - 10", "[roundUpToPowerOf10]") {
    REQUIRE(plg::kde::roundUpToPowerOf10(1) == Approx(10.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(3.1) == Approx(10.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(4) == Approx(10.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(5.9) == Approx(10.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(12) == Approx(100.0));
}

TEST_CASE("roundUpToPowerOf10 - 100", "[roundUpToPowerOf10]") {
    REQUIRE(plg::kde::roundUpToPowerOf10(23) == Approx(100.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(48) == Approx(100.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(98) == Approx(100.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(198) == Approx(1000.0));
}

TEST_CASE("roundUpToPowerOf10 - positive real", "[roundUpToPowerOf10]") {
    REQUIRE(plg::kde::roundUpToPowerOf10(0.76) == Approx(1.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(0.16) == Approx(1.0));
}

TEST_CASE("roundUpToPowerOf10 - negative real", "[roundUpToPowerOf10]") {
    REQUIRE(plg::kde::roundUpToPowerOf10(-0.76) == Approx(1.0));
    REQUIRE(plg::kde::roundUpToPowerOf10(-0.16) == Approx(1.0));
}
