#include <catch2/catch_test_macros.hpp>

#include "../../generator/RScriptGenerator.h"

#include <QTextDocument>

using namespace plg::rscript;

namespace {
api::ColumnReport makeColumn(const QString& name, const unsigned position, const QString& type) {
    api::ColumnReport column;
    column.name = name;
    column.position = position;
    column.type = type;
    return column;
}

api::ScriptSpec makeSpec() {
    api::ScriptSpec spec;
    spec.dataframe = QStringLiteral("people");
    spec.filePath = QStringLiteral("/data/people.csv");
    spec.delimiter = QStringLiteral(";");
    spec.language = api::ScriptLanguage::R;
    return spec;
}

api::FileReport makeReport(const QVector<api::ColumnReport>& columns) {
    api::FileReport report;
    report.path = QStringLiteral("/data/people.csv");
    report.rows = 10;
    report.columns = static_cast<unsigned>(columns.size());
    report.data = columns;
    return report;
}

QString generate(const api::ScriptSpec& spec, const api::FileReport& report) {
    QTextDocument script;
    const RScriptGenerator generator(spec, report);
    generator.generate(script);
    return script.toPlainText();
}
}  // namespace

TEST_CASE("header names the data frame, file and dimensions", "[RScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.languageVersion = QStringLiteral(">= 4.1");
    const QString script = generate(spec, makeReport({makeColumn("age", 0, "int")}));

    REQUIRE(script.startsWith("# R script for data frame: people\n"));
    REQUIRE(script.contains("# Source file: /data/people.csv\n"));
    REQUIRE(script.contains("# Rows: 10, Columns: 1\n"));
    REQUIRE(script.contains("# Requires R >= 4.1\n"));
}

TEST_CASE("header omits the R version when the spec has none", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));
    REQUIRE_FALSE(script.contains("# Requires R"));
}

TEST_CASE("newlines in header values cannot end a comment", "[RScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.dataframe = QStringLiteral("people\nq()");
    const QString script = generate(spec, makeReport({}));

    REQUIRE(script.contains("# R script for data frame: people q()\n"));
    REQUIRE_FALSE(script.contains("\nq()"));
}

TEST_CASE("load uses the spec's file path and delimiter", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));

    REQUIRE(script.contains("library(stats)\nlibrary(utils)\n"));
    REQUIRE(script.contains("csvFile <- \"/data/people.csv\"\n"));
    REQUIRE(script.contains("  sep = \";\",\n"));
    REQUIRE(script.contains("  colClasses = \"character\",\n"));
    REQUIRE(script.contains("stopifnot(ncol(data) == 1)\n"));
}

TEST_CASE("load falls back to the report path and a comma delimiter", "[RScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.filePath.clear();
    spec.delimiter.clear();
    api::FileReport report = makeReport({makeColumn("age", 0, "int")});
    report.path = QStringLiteral("/other/file.csv");

    const QString script = generate(spec, report);
    REQUIRE(script.contains("csvFile <- \"/other/file.csv\"\n"));
    REQUIRE(script.contains("  sep = \",\",\n"));
}

TEST_CASE("load escapes a tab delimiter and backslashes in the path", "[RScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.filePath = QStringLiteral("C:\\data\\people.tsv");
    spec.delimiter = QStringLiteral("\t");

    const QString script = generate(spec, makeReport({}));
    REQUIRE(script.contains(R"(csvFile <- "C:\\data\\people.tsv")"));
    REQUIRE(script.contains(R"(  sep = "\t",)"));
}

TEST_CASE("load skips the column count check when the report has no column count", "[RScriptGenerator]") {
    api::FileReport report = makeReport({makeColumn("age", 0, "int")});
    report.columns = 0;
    REQUIRE_FALSE(generate(makeSpec(), report).contains("stopifnot"));
}

TEST_CASE("columns are converted by type using 1-based indexes", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int"), makeColumn("name", 1, "characterColumn"),
                                                            makeColumn("joined", 2, "dateColumn"), makeColumn("grade", 3, "categoryColumn"),
                                                            makeColumn("active", 4, "booleanColumn")}));

    REQUIRE(script.contains("data[[1]] <- as.numeric(data[[1]])\n"));
    REQUIRE_FALSE(script.contains("data[[2]] <-"));
    REQUIRE(script.contains("data[[3]] <- as.Date(data[[3]], format = \"%Y-%m-%d\")\n"));
    REQUIRE(script.contains("data[[4]] <- factor(data[[4]])\n"));
    REQUIRE(script.contains("data[[5]] <- as.logical(data[[5]])\n"));
}

TEST_CASE("type names are matched case-insensitively in short and long forms", "[RScriptGenerator]") {
    const QString script =
        generate(makeSpec(), makeReport({makeColumn("a", 0, "integerColumn"), makeColumn("b", 1, " REAL "), makeColumn("c", 2, "double"),
                                         makeColumn("d", 3, "factor"), makeColumn("e", 4, "logical"), makeColumn("f", 5, "mixedColumn")}));

    REQUIRE(script.contains("acolumn <- numericStats(data[[1]])\n"));
    REQUIRE(script.contains("bcolumn <- numericStats(data[[2]])\n"));
    REQUIRE(script.contains("ccolumn <- numericStats(data[[3]])\n"));
    REQUIRE(script.contains("dcolumn <- categoryStats(data[[4]])\n"));
    REQUIRE(script.contains("ecolumn <- booleanStats(data[[5]])\n"));
    REQUIRE(script.contains("fcolumn <- characterStats(data[[6]])\n"));
}

TEST_CASE("file summary reports size, rows and columns", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({}));

    REQUIRE(script.contains("fileSummary <- list(\n"));
    REQUIRE(script.contains("  sizeKB = round(file.size(csvFile) / 1024, 1),\n"));
    REQUIRE(script.contains("  rows = nrow(data),\n"));
    REQUIRE(script.contains("  columns = ncol(data)\n"));
}

TEST_CASE("only stats functions for the kinds present are emitted", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));

    REQUIRE(script.contains("numericStats <- function(x) {\n"));
    REQUIRE_FALSE(script.contains("characterStats <- function"));
    REQUIRE_FALSE(script.contains("dateStats <- function"));
    REQUIRE_FALSE(script.contains("categoryStats <- function"));
    REQUIRE_FALSE(script.contains("booleanStats <- function"));
    REQUIRE_FALSE(script.contains("mostCommon <- function"));
}

TEST_CASE("mostCommon is emitted for character, date and category columns", "[RScriptGenerator]") {
    for (const char* type : {"character", "date", "category"}) {
        const QString script = generate(makeSpec(), makeReport({makeColumn("x", 0, type)}));
        INFO(type);
        REQUIRE(script.contains("mostCommon <- function(x, n) {\n"));
        REQUIRE(script.contains("mostCommon = mostCommon(valid, 5)\n"));
    }
    REQUIRE_FALSE(generate(makeSpec(), makeReport({makeColumn("x", 0, "boolean")})).contains("mostCommon"));
}

TEST_CASE("stats functions return early when a column has no valid values", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));
    REQUIRE(script.contains("  if (length(valid) == 0) {\n    return(list(valid = 0L, missing = length(x)))\n  }\n"));
}

TEST_CASE("column variable names are made valid and suffixed with column", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("my-col", 0, "int"), makeColumn("1st", 1, "int")}));

    REQUIRE(script.contains("my.colcolumn <- numericStats(data[[1]])\n"));
    REQUIRE(script.contains("X1stcolumn <- numericStats(data[[2]])\n"));
}

TEST_CASE("colliding column variable names get the column index appended", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("a b", 0, "int"), makeColumn("a.b", 1, "int")}));

    REQUIRE(script.contains("a.bcolumn <- numericStats(data[[1]])\n"));
    REQUIRE(script.contains("a.bcolumn2 <- numericStats(data[[2]])\n"));
    REQUIRE(script.contains("str(a.bcolumn2)\n"));
}

TEST_CASE("outputs print the file summary and each column under a quoted title", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int"), makeColumn("say \"hi\"", 1, "character")}));

    REQUIRE(script.contains("print(fileSummary)\n"));
    REQUIRE(script.contains("cat(\"\\n\", \"Column 1: age\", \"\\n\", sep = \"\")\nstr(agecolumn)\n"));
    REQUIRE(script.contains(R"(cat("\n", "Column 2: say \"hi\"", "\n", sep = ""))"));
}

TEST_CASE("sections are written in order", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));

    const qsizetype header = script.indexOf("# R script");
    const qsizetype libraries = script.indexOf("library(stats)");
    const qsizetype load = script.indexOf("data <- read.table(");
    const qsizetype conversion = script.indexOf("data[[1]] <- as.numeric");
    const qsizetype summary = script.indexOf("fileSummary <- list(");
    const qsizetype functions = script.indexOf("numericStats <- function");
    const qsizetype variables = script.indexOf("agecolumn <- numericStats");
    const qsizetype outputs = script.indexOf("print(fileSummary)");

    REQUIRE(header == 0);
    REQUIRE(header < libraries);
    REQUIRE(libraries < load);
    REQUIRE(load < conversion);
    REQUIRE(conversion < summary);
    REQUIRE(summary < functions);
    REQUIRE(functions < variables);
    REQUIRE(variables < outputs);
}

TEST_CASE("a report with no columns still produces a loadable script", "[RScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({}));

    REQUIRE(script.contains("data <- read.table("));
    REQUIRE(script.contains("print(fileSummary)"));
    REQUIRE_FALSE(script.contains("Stats <- function"));
}
