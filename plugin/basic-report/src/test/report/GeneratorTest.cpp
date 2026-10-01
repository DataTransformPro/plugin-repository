#include <catch2/catch_test_macros.hpp>

#include "../../report/Generator.h"

#include <iostream>

using namespace plg::report;

// TEST_CASE("createReport includes the file path, row count and column count in the header", "[Generator]") {
//     FileReport report;
//     report.path = "/data/sample.csv";
//     report.rows = 42;
//     report.columns = 3;
//
//     Generator generator;
//     const QString result = generator.createReport(report);
//
//     REQUIRE(result.contains("/data/sample.csv"));
//     REQUIRE(result.contains("rows: 42"));
//     REQUIRE(result.contains("columns: 3"));
// }
//
// TEST_CASE("createReport works when the file has no columns", "[Generator]") {
//     FileReport report;
//     report.path = "/data/empty.csv";
//     report.rows = 0;
//     report.columns = 0;
//
//     Generator generator;
//     const QString result = generator.createReport(report);
//
//     REQUIRE(result.contains("/data/empty.csv"));
//     REQUIRE(result.contains("rows: 0"));
//     REQUIRE(result.contains("columns: 0"));
// }

TEST_CASE("createReport 3", "[Generator]") {
    api::ColumnReport column;
    column.name = "age";
    column.position = 0;
    column.type = "int";
    column.data.insert("min", "0");
    column.data.insert("max", "99");

    api::FileReport report;
    report.path = "/data/people.csv";
    report.rows = 10;
    report.columns = 1;
    report.data.append(column);

    Generator generator;
    const QString result = generator.createReport(report);

    std::cout << result.toStdString() << std::endl;
    REQUIRE(result.contains("/data/people.csv"));
}
