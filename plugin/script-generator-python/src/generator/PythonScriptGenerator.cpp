#include "PythonScriptGenerator.h"

#include "PythonScriptWriter.h"

#include <algorithm>
#include <set>
#include <string>
#include <vector>

namespace plg::pyscript {

namespace {
// number of most frequent values reported for character columns
constexpr unsigned commonValueCount = 5;

// how a column's text is converted, and which emitted Python stats function summarises it
enum class StatsKind : quint8 { Integer, Real, Character, Date, Boolean };

/**
 * maps a column type name to its stats kind. Accepts both short names ("int", "numeric") and
 * the application's ColumnType names ("integerColumn", "categoryColumn"); anything unrecognised
 * (category, mixed, NA, unknown) is summarised as character data
 */
StatsKind statsKind(const QString& type) {
    const QString t = type.trimmed().toLower();
    if (t.startsWith(QStringLiteral("int"))) {
        return StatsKind::Integer;
    }
    if (t.startsWith(QStringLiteral("real")) || t.startsWith(QStringLiteral("numeric")) || t.startsWith(QStringLiteral("double")) ||
        t.startsWith(QStringLiteral("float"))) {
        return StatsKind::Real;
    }
    if (t.startsWith(QStringLiteral("date"))) {
        return StatsKind::Date;
    }
    if (t.startsWith(QStringLiteral("bool")) || t.startsWith(QStringLiteral("logical"))) {
        return StatsKind::Boolean;
    }
    return StatsKind::Character;
}

std::string statsFunction(const StatsKind kind) {
    switch (kind) {
        case StatsKind::Integer:
        case StatsKind::Real:
            return "numeric_stats";
        case StatsKind::Date:
            return "date_stats";
        case StatsKind::Boolean:
            return "boolean_stats";
        case StatsKind::Character:
            break;
    }
    return "character_stats";
}

// names of the values returned by each stats function, in return order
std::vector<std::string> statsNames(const StatsKind kind) {
    switch (kind) {
        case StatsKind::Integer:
        case StatsKind::Real:
            return {"missing", "min", "max", "mean", "median", "sum"};
        case StatsKind::Date:
            return {"missing", "oldest", "newest"};
        case StatsKind::Boolean:
            return {"missing", "true", "false"};
        case StatsKind::Character:
            break;
    }
    return {"missing", "empty", "shortest", "longest", "common"};
}

// Python expression for a column's values, converted to the column's type; 0-based index
std::string columnValues(const api::ColumnReport& column) {
    const std::string cells = "column(" + std::to_string(column.position) + ")";
    switch (statsKind(column.type)) {
        case StatsKind::Integer:
            return "convert(" + cells + ", int)";
        case StatsKind::Real:
            return "convert(" + cells + ", float)";
        case StatsKind::Date:
            return "convert(" + cells + ", date.fromisoformat)";
        case StatsKind::Boolean:
            return "convert(" + cells + ", to_bool)";
        case StatsKind::Character:
            break;
    }
    return cells;
}

// text safe to place in a Python comment: a newline would end the comment
std::string commentText(const QString& text) {
    QString result = text;
    result.replace(QLatin1Char('\r'), QLatin1Char(' ')).replace(QLatin1Char('\n'), QLatin1Char(' '));
    return result.toStdString();
}

/**
 * one Python variable name prefix per column, in report order: makeName(name), with the
 * column's 1-based index appended when two names collide
 */
std::vector<std::string> variableNames(const api::FileReport& fileReport) {
    std::vector<std::string> names;
    std::set<std::string> used;
    for (const auto& column : fileReport.data) {
        std::string name = PythonScriptWriter::makeName(column.name.toStdString());
        if (used.contains(name)) {
            name += std::to_string(column.position + 1);
        }
        used.insert(name);
        names.push_back(std::move(name));
    }
    return names;
}

// PEP 8: two blank lines after a top level function
void endFunction(PythonScriptWriter& writer) {
    writer.endBlock();
    writer.blank();
    writer.blank();
}
}  // namespace

PythonScriptGenerator::PythonScriptGenerator(const api::ScriptSpec& spec, const api::FileReport& fileReport) : _spec(spec), _fileReport(fileReport) {
}

void PythonScriptGenerator::generate(QTextDocument& script) const {
    PythonScriptWriter writer;
    writeHeader(writer);
    writeImports(writer);
    writeLoad(writer);
    writeFileSummary(writer);
    writeHelperFunctions(writer);
    writeStatsFunctions(writer);
    writeColumnVariables(writer);

    script.setPlainText(QString::fromStdString(writer.text()));
}

void PythonScriptGenerator::writeHeader(PythonScriptWriter& writer) const {
    writer.comment("Python script for data frame: " + commentText(_spec.dataframe));
    writer.comment("Source file: " + commentText(_spec.filePath.isEmpty() ? _fileReport.path : _spec.filePath));
    writer.comment("Rows: " + std::to_string(_fileReport.rows) + ", Columns: " + std::to_string(_fileReport.columns));
    writer.comment("Requires Python " + (_spec.languageVersion.isEmpty() ? std::string(">= 3.10") : commentText(_spec.languageVersion)));
    writer.comment("Statistics are left in variables named <column>_<statistic>, e.g. age_mean");
    writer.blank();
}

void PythonScriptGenerator::writeImports(PythonScriptWriter& writer) const {
    // standard library only, so the script runs without installing packages
    writer.line("import csv");
    writer.line("import os");
    writer.line("import statistics");
    writer.line("from collections import Counter");
    writer.line("from datetime import date");
    writer.blank();
}

void PythonScriptGenerator::writeLoad(PythonScriptWriter& writer) const {
    const QString filePath = _spec.filePath.isEmpty() ? _fileReport.path : _spec.filePath;
    const QString delimiter = _spec.delimiter.isEmpty() ? QStringLiteral(",") : _spec.delimiter;

    writer.comment("load every cell as text; values are converted below");
    writer.assign("csv_file", PythonScriptWriter::quote(filePath.toStdString()));
    writer.beginBlock("with open(csv_file, newline=\"\", encoding=\"utf-8\") as file:");
    writer.assign("reader", "csv.reader(file, delimiter=" + PythonScriptWriter::quote(delimiter.toStdString()) + ")");
    writer.assign("header", "next(reader, [])");
    writer.assign("rows", "list(reader)");
    writer.endBlock();
    if (_fileReport.columns > 0) {
        const std::string columns = std::to_string(_fileReport.columns);
        writer.line("assert len(header) == " + columns + ", f\"expected " + columns + " columns, found {len(header)}\"");
    }
    writer.blank();
}

void PythonScriptGenerator::writeFileSummary(PythonScriptWriter& writer) const {
    writer.assign("file_size", "os.path.getsize(csv_file)");
    writer.assign("row_count", "len(rows)");
    writer.assign("column_count", "len(header)");
    writer.blank();
    writer.blank();
}

/**
 * emits column(), plus convert() and to_bool() only when a column needs them
 */
void PythonScriptGenerator::writeHelperFunctions(PythonScriptWriter& writer) const {
    const auto hasKind = [this](const StatsKind kind) {
        return std::ranges::any_of(_fileReport.data, [kind](const api::ColumnReport& column) { return statsKind(column.type) == kind; });
    };

    writer.comment("cells of one column; cells missing from short rows and \"NA\" become None");
    writer.beginBlock("def column(index: int) -> list[str | None]:");
    writer.line("return [row[index] if index < len(row) and row[index] != \"NA\" else None for row in rows]");
    endFunction(writer);

    if (std::ranges::any_of(_fileReport.data, [](const api::ColumnReport& column) { return statsKind(column.type) != StatsKind::Character; })) {
        writer.comment("parses each non-empty cell; empty and unparseable cells become None");
        writer.beginBlock("def convert(cells: list[str | None], parse) -> list:");
        writer.assign("values", "[]");
        writer.beginBlock("for cell in cells:");
        writer.beginBlock("try:");
        writer.line("values.append(parse(cell) if cell else None)");
        writer.endBlock();
        writer.beginBlock("except ValueError:");
        writer.line("values.append(None)");
        writer.endBlock();
        writer.endBlock();
        writer.line("return values");
        endFunction(writer);
    }

    if (hasKind(StatsKind::Boolean)) {
        writer.beginBlock("def to_bool(cell: str) -> bool:");
        writer.beginBlock("match cell.strip().lower():");
        writer.beginBlock("case \"true\" | \"t\" | \"yes\" | \"y\" | \"1\":");
        writer.line("return True");
        writer.endBlock();
        writer.beginBlock("case \"false\" | \"f\" | \"no\" | \"n\" | \"0\":");
        writer.line("return False");
        writer.endBlock();
        writer.endBlock();
        writer.line("raise ValueError(cell)");
        endFunction(writer);
    }
}

/**
 * emits a stats function only for the kinds of column present. Each returns a tuple of the values
 * named by statsNames(), with None for statistics of a column that has no valid values
 */
void PythonScriptGenerator::writeStatsFunctions(PythonScriptWriter& writer) const {
    const auto hasKind = [this](const StatsKind kind) {
        return std::ranges::any_of(_fileReport.data, [kind](const api::ColumnReport& column) { return statsKind(column.type) == kind; });
    };
    const auto writeValid = [&writer] {
        writer.assign("valid", "[v for v in values if v is not None]");
        writer.assign("missing", "len(values) - len(valid)");
    };

    if (hasKind(StatsKind::Integer) || hasKind(StatsKind::Real)) {
        writer.beginBlock("def numeric_stats(values: list[int | float | None]) -> tuple:");
        writeValid();
        writer.beginBlock("if not valid:");
        writer.line("return missing, None, None, None, None, 0");
        writer.endBlock();
        writer.line("return missing, min(valid), max(valid), statistics.mean(valid), statistics.median(valid), sum(valid)");
        endFunction(writer);
    }

    if (hasKind(StatsKind::Character)) {
        writer.comment("common: the most frequent values as (value, count) pairs, highest count first");
        writer.beginBlock("def character_stats(values: list[str | None]) -> tuple:");
        writeValid();
        writer.beginBlock("if not valid:");
        writer.line("return missing, 0, None, None, []");
        writer.endBlock();
        writer.assign("lengths", "[len(v) for v in valid]");
        writer.line("return missing, valid.count(\"\"), min(lengths), max(lengths), Counter(valid).most_common(" + std::to_string(commonValueCount) +
                    ")");
        endFunction(writer);
    }

    if (hasKind(StatsKind::Date)) {
        writer.beginBlock("def date_stats(values: list[date | None]) -> tuple:");
        writeValid();
        writer.beginBlock("if not valid:");
        writer.line("return missing, None, None");
        writer.endBlock();
        writer.line("return missing, min(valid), max(valid)");
        endFunction(writer);
    }

    if (hasKind(StatsKind::Boolean)) {
        writer.beginBlock("def boolean_stats(values: list[bool | None]) -> tuple:");
        writeValid();
        writer.assign("true_count", "sum(valid)");
        writer.line("return missing, true_count, len(valid) - true_count");
        endFunction(writer);
    }
}

void PythonScriptGenerator::writeColumnVariables(PythonScriptWriter& writer) const {
    const std::vector<std::string> names = variableNames(_fileReport);
    for (qsizetype i = 0; i < _fileReport.data.size(); ++i) {
        const auto& column = _fileReport.data[i];
        const StatsKind kind = statsKind(column.type);

        std::string targets;
        for (const auto& stat : statsNames(kind)) {
            targets += (targets.empty() ? "" : ", ") + names[i] + "_" + stat;
        }
        writer.comment("Column " + std::to_string(column.position + 1) + ": " + commentText(column.name) + " (" + commentText(column.type) + ")");
        writer.assign(targets, statsFunction(kind) + "(" + columnValues(column) + ")");
    }
}

}  // namespace plg::pyscript
