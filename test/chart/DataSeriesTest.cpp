
#include <iostream>
#include <catch2/catch_test_macros.hpp>
#include "catch2/matchers/catch_matchers.hpp"
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <QtTest/qtestcase.h>
#include "DataSeries.h"

TEST_CASE("basic double", "[DataSeries]"){
    DataSeries<double> series;
    std::vector data = {1.0,2.0,3.0,4.0};
    series.setData(data);
    QCOMPARE(series.size(), 4);
    REQUIRE_THAT(series[1] , Catch::Matchers::WithinAbs(2.0, 0.1));
}

TEST_CASE("default constructed DataSeries is empty", "[DataSeries]"){
    DataSeries<int> series;

    REQUIRE(series.size() == 0);
}

TEST_CASE("DataSeries constructs from an existing vector", "[DataSeries]"){
    DataSeries<int> series(std::vector<int>{1, 2, 3});

    REQUIRE(series.size() == 3);
    REQUIRE(series[0] == 1);
    REQUIRE(series[2] == 3);
}

TEST_CASE("setData replaces previously held values", "[DataSeries]"){
    DataSeries<int> series(std::vector<int>{1, 2, 3});

    series.setData({4, 5});

    REQUIRE(series.size() == 2);
    REQUIRE(series[0] == 4);
    REQUIRE(series[1] == 5);
}

TEST_CASE("operator[] throws on out-of-range access", "[DataSeries]"){
    DataSeries<int> series(std::vector<int>{1, 2});

    REQUIRE_THROWS_AS(series[2], std::out_of_range);
}

TEST_CASE("operator[] allows in-place mutation", "[DataSeries]"){
    DataSeries<int> series(std::vector<int>{1, 2, 3});

    series[1] = 42;

    REQUIRE(series[1] == 42);
}

TEST_CASE("DataSeries supports range-based iteration", "[DataSeries]"){
    DataSeries<int> series(std::vector<int>{1, 2, 3});

    int sum = 0;
    for (int value : series) {
        sum += value;
    }

    REQUIRE(sum == 6);
}

TEST_CASE("const DataSeries supports range-based iteration", "[DataSeries]"){
    const DataSeries<int> series(std::vector<int>{1, 2, 3});

    int sum = 0;
    for (int value : series) {
        sum += value;
    }

    REQUIRE(sum == 6);
}

TEST_CASE("move construction transfers values", "[DataSeries]"){
    DataSeries<int> source(std::vector<int>{1, 2, 3});

    DataSeries<int> moved(std::move(source));

    REQUIRE(moved.size() == 3);
    REQUIRE(moved[0] == 1);
}
