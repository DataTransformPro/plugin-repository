#include <catch2/catch_test_macros.hpp>
#include "catch2/matchers/catch_matchers.hpp"
#include <QtTest/qtestcase.h>

#include "MathUtil.h"


TEST_CASE("roundUpToPowerOf10 - 10", "[roundUpToPowerOf10]"){
    REQUIRE(dtp::roundUpToPowerOf10(1) == 0.1);
    REQUIRE(dtp::roundUpToPowerOf10(4) == 10.0);
    REQUIRE(dtp::roundUpToPowerOf10(5.9) == 10.0);
    REQUIRE(dtp::roundUpToPowerOf10(12) == 10.0);
}

TEST_CASE("roundUpToPowerOf10 - 100", "[roundUpToPowerOf10]"){
    REQUIRE(dtp::roundUpToPowerOf10(23) == 10.0);
    REQUIRE(dtp::roundUpToPowerOf10(48) == 100.0);
    REQUIRE(dtp::roundUpToPowerOf10(98) == 100.0);
    REQUIRE(dtp::roundUpToPowerOf10(198) == 100.0);
}

