#include <catch2/catch_test_macros.hpp>

#include "../../generator/PythonScriptGenerator.h"

#include <QTextDocument>

using namespace plg::pyscript;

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
    spec.language = api::ScriptLanguage::Python;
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
    const PythonScriptGenerator generator(spec, report);
    generator.generate(script);
    return script.toPlainText();
}
}  // namespace

TEST_CASE("header names the data frame, file, dimensions and Python version", "[PythonScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.languageVersion = QStringLiteral(">= 3.12");
    const QString script = generate(spec, makeReport({makeColumn("age", 0, "int")}));

    REQUIRE(script.startsWith("# Python script for data frame: people\n"));
    REQUIRE(script.contains("# Source file: /data/people.csv\n"));
    REQUIRE(script.contains("# Rows: 10, Columns: 1\n"));
    REQUIRE(script.contains("# Requires Python >= 3.12\n"));
}

TEST_CASE("header defaults to Python 3.10 when the spec has no version", "[PythonScriptGenerator]") {
    REQUIRE(generate(makeSpec(), makeReport({})).contains("# Requires Python >= 3.10\n"));
}

TEST_CASE("newlines in header values cannot end a comment", "[PythonScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.dataframe = QStringLiteral("people\nimport os");
    const QString script = generate(spec, makeReport({}));

    REQUIRE(script.contains("# Python script for data frame: people import os\n"));
    REQUIRE_FALSE(script.contains("\nimport os\nimport os"));
}

TEST_CASE("load uses the spec's file path and delimiter", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));

    REQUIRE(script.contains("import csv\nimport os\nimport statistics\n"));
    REQUIRE(script.contains("csv_file = \"/data/people.csv\"\n"));
    REQUIRE(script.contains("    reader = csv.reader(file, delimiter=\";\")\n"));
    REQUIRE(script.contains("assert len(header) == 1, f\"expected 1 columns, found {len(header)}\"\n"));
}

TEST_CASE("load falls back to the report path and a comma delimiter", "[PythonScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.filePath.clear();
    spec.delimiter.clear();
    api::FileReport report = makeReport({makeColumn("age", 0, "int")});
    report.path = QStringLiteral("/other/file.csv");

    const QString script = generate(spec, report);
    REQUIRE(script.contains("csv_file = \"/other/file.csv\"\n"));
    REQUIRE(script.contains("delimiter=\",\""));
}

TEST_CASE("load escapes a tab delimiter and backslashes in the path", "[PythonScriptGenerator]") {
    api::ScriptSpec spec = makeSpec();
    spec.filePath = QStringLiteral("C:\\data\\people.tsv");
    spec.delimiter = QStringLiteral("\t");

    const QString script = generate(spec, makeReport({}));
    REQUIRE(script.contains(R"(csv_file = "C:\\data\\people.tsv")"));
    REQUIRE(script.contains(R"(delimiter="\t")"));
}

TEST_CASE("load skips the column count check when the report has no column count", "[PythonScriptGenerator]") {
    api::FileReport report = makeReport({makeColumn("age", 0, "int")});
    report.columns = 0;
    REQUIRE_FALSE(generate(makeSpec(), report).contains("assert"));
}

TEST_CASE("file summary reports size, rows and columns", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({}));

    REQUIRE(script.contains("file_size = os.path.getsize(csv_file)\n"));
    REQUIRE(script.contains("row_count = len(rows)\n"));
    REQUIRE(script.contains("column_count = len(header)\n"));
}

TEST_CASE("columns are converted by type using 0-based indexes", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int"), makeColumn("name", 1, "characterColumn"),
                                                            makeColumn("joined", 2, "dateColumn"), makeColumn("rbc", 3, "Real"),
                                                            makeColumn("active", 4, "booleanColumn")}));

    REQUIRE(script.contains("numeric_stats(convert(column(0), int))\n"));
    REQUIRE(script.contains("character_stats(column(1))\n"));
    REQUIRE(script.contains("date_stats(convert(column(2), date.fromisoformat))\n"));
    REQUIRE(script.contains("numeric_stats(convert(column(3), float))\n"));
    REQUIRE(script.contains("boolean_stats(convert(column(4), to_bool))\n"));
}

TEST_CASE("type names are matched case-insensitively in short and long forms", "[PythonScriptGenerator]") {
    const QString script =
        generate(makeSpec(), makeReport({makeColumn("a", 0, "integerColumn"), makeColumn("b", 1, " REAL "), makeColumn("c", 2, "double"),
                                         makeColumn("d", 3, "categoryColumn"), makeColumn("e", 4, "logical"), makeColumn("f", 5, "mixedColumn")}));

    REQUIRE(script.contains("= numeric_stats(convert(column(0), int))\n"));
    REQUIRE(script.contains("= numeric_stats(convert(column(1), float))\n"));
    REQUIRE(script.contains("= numeric_stats(convert(column(2), float))\n"));
    REQUIRE(script.contains("= character_stats(column(3))\n"));
    REQUIRE(script.contains("= boolean_stats(convert(column(4), to_bool))\n"));
    REQUIRE(script.contains("= character_stats(column(5))\n"));
}

TEST_CASE("each statistic is assigned to its own column variable", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("id", 0, "Integer"), makeColumn("name", 1, "Character"),
                                                            makeColumn("date", 2, "Date"), makeColumn("ok", 3, "Boolean")}));

    REQUIRE(script.contains("# Column 1: id (Integer)\nid_missing, id_min, id_max, id_mean, id_median, id_sum = numeric_stats("));
    REQUIRE(script.contains("name_missing, name_empty, name_shortest, name_longest, name_common = character_stats("));
    REQUIRE(script.contains("date_missing, date_oldest, date_newest = date_stats("));
    REQUIRE(script.contains("ok_missing, ok_true, ok_false = boolean_stats("));
}

TEST_CASE("only helper and stats functions for the kinds present are emitted", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));

    REQUIRE(script.contains("def column(index: int) -> list[str | None]:\n"));
    REQUIRE(script.contains("def convert("));
    REQUIRE(script.contains("def numeric_stats("));
    REQUIRE_FALSE(script.contains("def to_bool("));
    REQUIRE_FALSE(script.contains("def character_stats("));
    REQUIRE_FALSE(script.contains("def date_stats("));
    REQUIRE_FALSE(script.contains("def boolean_stats("));
}

TEST_CASE("convert is omitted when every column is character data", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("name", 0, "character")}));

    REQUIRE_FALSE(script.contains("def convert("));
    REQUIRE(script.contains("Counter(valid).most_common(5)\n"));
}

TEST_CASE("stats functions return early when a column has no valid values", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));
    REQUIRE(script.contains("    if not valid:\n        return missing, None, None, None, None, 0\n"));
}

TEST_CASE("column variable names are made valid", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("my-col", 0, "int"), makeColumn("1st", 1, "int")}));

    REQUIRE(script.contains("my_col_missing, my_col_min,"));
    REQUIRE(script.contains("x1st_missing, x1st_min,"));
}

TEST_CASE("colliding column variable names get the column index appended", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("a b", 0, "int"), makeColumn("a.b", 1, "int")}));

    REQUIRE(script.contains("a_b_missing, a_b_min,"));
    REQUIRE(script.contains("a_b2_missing, a_b2_min,"));
}

TEST_CASE("the script prints nothing", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int"), makeColumn("name", 1, "character")}));
    REQUIRE_FALSE(script.contains("print("));
}

TEST_CASE("sections are written in order", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({makeColumn("age", 0, "int")}));

    const qsizetype header = script.indexOf("# Python script");
    const qsizetype imports = script.indexOf("import csv");
    const qsizetype load = script.indexOf("with open(csv_file");
    const qsizetype summary = script.indexOf("file_size = ");
    const qsizetype helpers = script.indexOf("def column(");
    const qsizetype functions = script.indexOf("def numeric_stats(");
    const qsizetype variables = script.indexOf("age_missing, ");

    REQUIRE(header == 0);
    REQUIRE(header < imports);
    REQUIRE(imports < load);
    REQUIRE(load < summary);
    REQUIRE(summary < helpers);
    REQUIRE(helpers < functions);
    REQUIRE(functions < variables);
}

TEST_CASE("a report with no columns still produces a loadable script", "[PythonScriptGenerator]") {
    const QString script = generate(makeSpec(), makeReport({}));

    REQUIRE(script.contains("with open(csv_file"));
    REQUIRE(script.contains("row_count = len(rows)"));
    REQUIRE_FALSE(script.contains("_stats("));
}
