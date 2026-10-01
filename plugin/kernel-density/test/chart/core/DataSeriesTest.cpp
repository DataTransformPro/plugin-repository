#include <QtTest/qtestcase.h>

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <iostream>

#include "../../../src/chart/core/DataSeries.h"
#include "catch2/matchers/catch_matchers.hpp"

using namespace plg::kde;

TEST_CASE("basic double", "[DataSeries]") {
    DataSeries<double> series;
    std::vector data = {1.0, 2.0, 3.0, 4.0};
    series.setData(data);
    QCOMPARE(series.size(), 4);
    REQUIRE(series[1] == Catch::Approx(2.0));
}

TEST_CASE("default constructed DataSeries is empty", "[DataSeries]") {
    DataSeries<int> series;

    REQUIRE(series.size() == 0);
}

TEST_CASE("DataSeries constructs from an existing vector", "[DataSeries]") {
    DataSeries<int> series(std::vector{1, 2, 3});

    REQUIRE(series.size() == 3);
    REQUIRE(series[0] == 1);
    REQUIRE(series[2] == 3);
}

TEST_CASE("setData replaces previously held values", "[DataSeries]") {
    DataSeries<int> series(std::vector{1, 2, 3});

    series.setData({4, 5});

    REQUIRE(series.size() == 2);
    REQUIRE(series[0] == 4);
    REQUIRE(series[1] == 5);
}

TEST_CASE("operator[] throws on out-of-range access", "[DataSeries]") {
    DataSeries<int> series(std::vector{1, 2});

    REQUIRE_THROWS_AS(series[2], std::out_of_range);
}

TEST_CASE("operator[] allows in-place mutation", "[DataSeries]") {
    DataSeries<int> series(std::vector{1, 2, 3});

    series[1] = 42;

    REQUIRE(series[1] == 42);
}

TEST_CASE("DataSeries supports range-based iteration", "[DataSeries]") {
    DataSeries<int> series(std::vector{1, 2, 3});

    int sum = 0;
    for (int value : series) {
        sum += value;
    }

    REQUIRE(sum == 6);
}

TEST_CASE("const DataSeries supports range-based iteration", "[DataSeries]") {
    const DataSeries<int> series(std::vector{1, 2, 3});

    int sum = 0;
    for (int value : series) {
        sum += value;
    }

    REQUIRE(sum == 6);
}

TEST_CASE("move construction transfers values", "[DataSeries]") {
    DataSeries<int> source(std::vector{1, 2, 3});

    DataSeries<int> moved(std::move(source));

    REQUIRE(moved.size() == 3);
    REQUIRE(moved[0] == 1);
}

TEST_CASE("valueAt widens the value at an index to double", "[DataSeries]") {
    DataSeries<int> series(std::vector{7, 9});

    REQUIRE(series.valueAt(0) == Catch::Approx(7.0));
    REQUIRE(series.valueAt(1) == Catch::Approx(9.0));
}

TEST_CASE("valueAt throws on out-of-range access", "[DataSeries]") {
    DataSeries<int> series(std::vector{1, 2});

    REQUIRE_THROWS_AS(series.valueAt(2), std::out_of_range);
}

TEST_CASE("summary computes min, max and count for integers", "[DataSeries]") {
    DataSeries<int> series(std::vector{4, 1, 9, 3});

    SeriesSummaryPtr summary = series.summary();

    REQUIRE(summary->min == Catch::Approx(1));
    REQUIRE(summary->max == Catch::Approx(9));
    REQUIRE(summary->n == Catch::Approx(4));
}

TEST_CASE("summary computes min, max and count for doubles", "[DataSeries]") {
    DataSeries<double> series(std::vector<double>{0.5, 10.2, 0.05});

    SeriesSummaryPtr summary = series.summary();

    REQUIRE(summary->min == Catch::Approx(0.05));
    REQUIRE(summary->max == Catch::Approx(10.2));
    REQUIRE(summary->n == Catch::Approx(3));
}

TEST_CASE("summary of a single-value series reports that value as both min and max", "[DataSeries]") {
    DataSeries<int> series(std::vector{42});

    SeriesSummaryPtr summary = series.summary();

    REQUIRE(summary->min == Catch::Approx(42));
    REQUIRE(summary->max == Catch::Approx(42));
    REQUIRE(summary->n == Catch::Approx(1));
}

TEST_CASE("DataSeriesBase pointer exposes size, valueAt and summary polymorphically", "[DataSeries]") {
    DataSeriesPtr series = std::make_shared<DataSeries<int>>(std::vector{1, 2, 3});

    REQUIRE(series->size() == 3);
    REQUIRE(series->valueAt(1) == Catch::Approx(2.0));
    REQUIRE(series->summary()->max == Catch::Approx(3));
}
