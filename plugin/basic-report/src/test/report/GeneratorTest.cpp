#include <catch2/catch_test_macros.hpp>

#include "../../report/Generator.h"

#include <QLocale>
#include <QTextDocument>
#include <QTextFrame>
#include <QTextTable>
#include <filesystem>
#include <fstream>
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

    const Generator generator;
    const QString result = generator.createHtml(report);

    std::cout << result.toStdString() << std::endl;
    REQUIRE(result.contains("/data/people.csv"));
}

TEST_CASE("createReport fills a QTextDocument with a header and a column table", "[Generator]") {
    const auto path = std::filesystem::temp_directory_path() / "generator_test_people.csv";
    {
        std::ofstream file(path);
        file << "age,iq\n45,105\n";
    }

    api::ColumnReport age;
    age.name = "age";
    age.position = 0;
    age.type = "int";
    age.data.insert("min", "0");
    age.data.insert("max", "99");
    age.data.insert("valid", "8");
    age.data.insert("missing", "2");

    api::ColumnReport iq;
    iq.name = "iq";
    iq.position = 1;
    iq.type = "numeric";
    iq.data.insert("freqs", "10 distinct values");
    iq.data.insert("valid", "9");
    iq.data.insert("missing", "1");

    api::FileReport report;
    report.path = QString::fromStdString(path.string());
    report.rows = 10;
    report.columns = 2;
    report.data = {age, iq};

    QTextDocument document;
    const Generator generator;
    generator.createReport(report, document);
    std::filesystem::remove(path);

    const QString text = document.toPlainText();
    REQUIRE(text.contains("generator_test_people.csv"));
    REQUIRE(text.contains(report.path));
    REQUIRE(text.contains("Missing values"));
    REQUIRE(text.contains("File size"));

    QVector<QTextTable*> tables;
    for (QTextFrame* frame : document.rootFrame()->childFrames()) {
        if (auto* table = qobject_cast<QTextTable*>(frame)) {
            tables.append(table);
        }
    }
    REQUIRE(tables.size() == 2);

    // header table: Report Created, Location, Rows, Columns, Missing values, File size
    const QTextTable* header = tables[0];
    REQUIRE(header->rows() == 6);
    REQUIRE(header->cellAt(0, 0).firstCursorPosition().block().text() == "Report Created");
    REQUIRE(header->cellAt(4, 1).firstCursorPosition().block().text() == "3");

    // column table: header row plus one row per column, four columns
    const QTextTable* columns = tables[1];
    REQUIRE(columns->rows() == 3);
    REQUIRE(columns->columns() == 4);

    const auto cellText = [&](int row, int column) {
        const QTextTableCell cell = columns->cellAt(row, column);
        QTextCursor cursor = cell.firstCursorPosition();
        cursor.setPosition(cell.lastCursorPosition().position(), QTextCursor::KeepAnchor);
        return cursor.selectedText().replace(QChar::ParagraphSeparator, '\n').replace(QChar::LineSeparator, '\n');
    };
    REQUIRE(cellText(0, 2) == "Data Type");
    REQUIRE(cellText(1, 0) == "1");
    REQUIRE(cellText(1, 1) == "age");
    REQUIRE(cellText(1, 2) == "int");
    REQUIRE(cellText(1, 3) == "max : 99\nmin : 0");
    REQUIRE(cellText(2, 1) == "iq");
    REQUIRE(cellText(2, 2) == "numeric");
    REQUIRE(cellText(2, 3).isEmpty());
}

TEST_CASE("createHtml formats numeric stats with thousands separators and no trailing zeros", "[Generator]") {
    // the generator formats with the default locale, so pin it and restore it afterwards
    struct LocaleGuard {
        const QLocale previous;
        ~LocaleGuard() { QLocale::setDefault(previous); }
    } guard{QLocale()};
    QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));

    api::ColumnReport column;
    column.name = "income";
    column.position = 1233;
    column.type = "numeric";
    column.data.insert("count", "1234567");
    column.data.insert("mean", "1234.500000");
    column.data.insert("min", "-2500.000");
    column.data.insert("max", "2.0");
    column.data.insert("small", "0.125");
    column.data.insert("mode", "abc");
    column.data.insert("label", "10 distinct values");

    api::FileReport report;
    report.path = "/data/income.csv";
    report.rows = 1234567;
    report.columns = 1;
    report.data.append(column);

    const QString result = Generator::createHtml(report);

    REQUIRE(result.contains("<td>1,234</td>"));
    REQUIRE(result.contains("count : 1,234,567"));
    REQUIRE(result.contains("mean : 1,234.5<"));
    REQUIRE(result.contains("min : -2,500<"));
    REQUIRE(result.contains("max : 2<"));
    REQUIRE(result.contains("small : 0.125<"));
    REQUIRE(result.contains("mode : abc"));
    REQUIRE(result.contains("label : 10 distinct values"));
    REQUIRE(result.contains("<td>1,234,567</td>"));
}
