#include "RScriptGenerator.h"

#include "RScriptWriter.h"

#include <algorithm>
#include <set>
#include <string>
#include <vector>

namespace plg::rscript {

namespace {
// number of most frequent values reported for non-numeric columns
constexpr unsigned commonValueCount = 5;
constexpr unsigned bytesPerKilobyte = 1024;

// which emitted R stats function summarises a column
enum class StatsKind : quint8 { Numeric, Character, Date, Category, Boolean };

/**
 * maps a column type name to its stats kind. Accepts both short names ("int", "numeric") and
 * the application's ColumnType names ("integerColumn", "categoryColumn"); anything unrecognised
 * (mixed, NA, unknown) is summarised as character data
 */
StatsKind statsKind(const QString& type) {
    const QString t = type.trimmed().toLower();
    if (t.startsWith(QStringLiteral("int")) || t.startsWith(QStringLiteral("real")) || t.startsWith(QStringLiteral("numeric")) ||
        t.startsWith(QStringLiteral("double")) || t.startsWith(QStringLiteral("float"))) {
        return StatsKind::Numeric;
    }
    if (t.startsWith(QStringLiteral("date"))) {
        return StatsKind::Date;
    }
    if (t.startsWith(QStringLiteral("categor")) || t.startsWith(QStringLiteral("factor"))) {
        return StatsKind::Category;
    }
    if (t.startsWith(QStringLiteral("bool")) || t.startsWith(QStringLiteral("logical"))) {
        return StatsKind::Boolean;
    }
    return StatsKind::Character;
}

std::string statsFunction(const StatsKind kind) {
    switch (kind) {
        case StatsKind::Numeric:
            return "numericStats";
        case StatsKind::Date:
            return "dateStats";
        case StatsKind::Category:
            return "categoryStats";
        case StatsKind::Boolean:
            return "booleanStats";
        case StatsKind::Character:
            break;
    }
    return "characterStats";
}

// R column reference by 1-based index, so column names never need escaping
std::string columnRef(const api::ColumnReport& column) {
    return "data[[" + std::to_string(column.position + 1) + "]]";
}

// text safe to place in an R comment: a newline would end the comment
std::string commentText(const QString& text) {
    QString result = text;
    result.replace(QLatin1Char('\r'), QLatin1Char(' ')).replace(QLatin1Char('\n'), QLatin1Char(' '));
    return result.toStdString();
}

/**
 * one R variable name per column, in report order: makeName(name) + "column", with the
 * column's 1-based index appended when two names collide
 */
std::vector<std::string> variableNames(const api::FileReport& fileReport) {
    std::vector<std::string> names;
    std::set<std::string> used;
    for (const auto& column : fileReport.data) {
        std::string name = RScriptWriter::makeName(column.name.toStdString()) + "column";
        if (used.contains(name)) {
            name += std::to_string(column.position + 1);
        }
        used.insert(name);
        names.push_back(std::move(name));
    }
    return names;
}
}  // namespace

RScriptGenerator::RScriptGenerator(const api::ScriptSpec& spec, const api::FileReport& fileReport) : _spec(spec), _fileReport(fileReport) {
}

void RScriptGenerator::generate(QTextDocument& script) const {
    RScriptWriter writer;
    writeHeader(writer);
    writeLibraries(writer);
    writeLoad(writer);
    writeTypeConversion(writer);
    writeFileSummary(writer);
    writeStatsFunctions(writer);
    writeColumnVariables(writer);
    writePrintOutputs(writer);

    script.setPlainText(QString::fromStdString(writer.text()));
}

void RScriptGenerator::writeHeader(RScriptWriter& writer) const {
    writer.comment("R script for data frame: " + commentText(_spec.dataframe));
    writer.comment("Source file: " + commentText(_spec.filePath.isEmpty() ? _fileReport.path : _spec.filePath));
    writer.comment("Rows: " + std::to_string(_fileReport.rows) + ", Columns: " + std::to_string(_fileReport.columns));
    if (!_spec.languageVersion.isEmpty()) {
        writer.comment("Requires R " + commentText(_spec.languageVersion));
    }
    writer.blank();
}

void RScriptGenerator::writeLibraries(RScriptWriter& writer) const {
    // base R only, so the script runs without installing packages
    writer.line("library(stats)");
    writer.line("library(utils)");
    writer.blank();
}

void RScriptGenerator::writeLoad(RScriptWriter& writer) const {
    const QString filePath = _spec.filePath.isEmpty() ? _fileReport.path : _spec.filePath;
    const QString delimiter = _spec.delimiter.isEmpty() ? QStringLiteral(",") : _spec.delimiter;

    writer.comment("load every column as text; types are converted below");
    writer.assign("csvFile", RScriptWriter::quote(filePath.toStdString()));
    writer.beginBlock("data <- read.table(");
    writer.line("csvFile,");
    writer.line("header = TRUE,");
    writer.line("sep = " + RScriptWriter::quote(delimiter.toStdString()) + ",");
    writer.line("quote = \"\\\"\",");
    writer.line("colClasses = \"character\",");
    writer.line("na.strings = c(\"\", \"NA\"),");
    writer.line("comment.char = \"\",");
    writer.line("check.names = FALSE");
    writer.endBlock(")");
    if (_fileReport.columns > 0) {
        writer.line("stopifnot(ncol(data) == " + std::to_string(_fileReport.columns) + ")");
    }
    writer.blank();
}

void RScriptGenerator::writeTypeConversion(RScriptWriter& writer) const {
    writer.comment("convert columns to the types detected when the file was loaded");
    for (const auto& column : _fileReport.data) {
        const std::string ref = columnRef(column);
        switch (statsKind(column.type)) {
            case StatsKind::Numeric:
                writer.assign(ref, "as.numeric(" + ref + ")");
                break;
            case StatsKind::Date:
                writer.assign(ref, "as.Date(" + ref + ", format = \"%Y-%m-%d\")");
                break;
            case StatsKind::Category:
                writer.assign(ref, "factor(" + ref + ")");
                break;
            case StatsKind::Boolean:
                writer.assign(ref, "as.logical(" + ref + ")");
                break;
            case StatsKind::Character:
                break;
        }
    }
    writer.blank();
}

void RScriptGenerator::writeFileSummary(RScriptWriter& writer) const {
    writer.beginBlock("fileSummary <- list(");
    writer.line("file = csvFile,");
    writer.line("sizeKB = round(file.size(csvFile) / " + std::to_string(bytesPerKilobyte) + ", 1),");
    writer.line("rows = nrow(data),");
    writer.line("columns = ncol(data)");
    writer.endBlock(")");
    writer.blank();
}

/**
 * emits a stats function only for the kinds of column present. Each returns a named list,
 * with just valid/missing counts when a column has no valid values
 */
void RScriptGenerator::writeStatsFunctions(RScriptWriter& writer) const {
    const auto hasKind = [this](const StatsKind kind) {
        return std::ranges::any_of(_fileReport.data, [kind](const api::ColumnReport& column) { return statsKind(column.type) == kind; });
    };
    const auto writeEmptyGuard = [&writer] {
        writer.beginBlock("if (length(valid) == 0) {");
        writer.line("return(list(valid = 0L, missing = length(x)))");
        writer.endBlock();
    };
    const std::string mostCommonCall = "mostCommon(valid, " + std::to_string(commonValueCount) + ")";

    if (hasKind(StatsKind::Character) || hasKind(StatsKind::Date) || hasKind(StatsKind::Category)) {
        writer.comment("most frequent values, highest count first");
        writer.beginBlock("mostCommon <- function(x, n) {");
        writer.line("c(head(sort(table(x), decreasing = TRUE), n))");
        writer.endBlock();
        writer.blank();
    }

    if (hasKind(StatsKind::Numeric)) {
        writer.beginBlock("numericStats <- function(x) {");
        writer.assign("valid", "x[!is.na(x)]");
        writeEmptyGuard();
        writer.beginBlock("list(");
        writer.line("valid = length(valid),");
        writer.line("missing = length(x) - length(valid),");
        writer.line("min = min(valid),");
        writer.line("max = max(valid),");
        writer.line("mean = mean(valid),");
        writer.line("median = median(valid),");
        writer.line("sd = sd(valid),");
        writer.line("quartiles = quantile(valid, c(0.25, 0.75), names = FALSE)");
        writer.endBlock(")");
        writer.endBlock();
        writer.blank();
    }

    if (hasKind(StatsKind::Character)) {
        writer.beginBlock("characterStats <- function(x) {");
        writer.assign("valid", "x[!is.na(x)]");
        writeEmptyGuard();
        writer.beginBlock("list(");
        writer.line("valid = length(valid),");
        writer.line("missing = length(x) - length(valid),");
        writer.line("distinct = length(unique(valid)),");
        writer.line("minLength = min(nchar(valid)),");
        writer.line("maxLength = max(nchar(valid)),");
        writer.line("mostCommon = " + mostCommonCall);
        writer.endBlock(")");
        writer.endBlock();
        writer.blank();
    }

    if (hasKind(StatsKind::Date)) {
        writer.beginBlock("dateStats <- function(x) {");
        writer.assign("valid", "x[!is.na(x)]");
        writeEmptyGuard();
        writer.beginBlock("list(");
        writer.line("valid = length(valid),");
        writer.line("missing = length(x) - length(valid),");
        writer.line("min = min(valid),");
        writer.line("max = max(valid),");
        writer.line("rangeDays = as.numeric(max(valid) - min(valid)),");
        writer.line("mostCommon = " + mostCommonCall);
        writer.endBlock(")");
        writer.endBlock();
        writer.blank();
    }

    if (hasKind(StatsKind::Category)) {
        writer.beginBlock("categoryStats <- function(x) {");
        writer.assign("valid", "x[!is.na(x)]");
        writeEmptyGuard();
        writer.beginBlock("list(");
        writer.line("valid = length(valid),");
        writer.line("missing = length(x) - length(valid),");
        writer.line("levels = nlevels(x),");
        writer.line("mostCommon = " + mostCommonCall);
        writer.endBlock(")");
        writer.endBlock();
        writer.blank();
    }

    if (hasKind(StatsKind::Boolean)) {
        writer.beginBlock("booleanStats <- function(x) {");
        writer.assign("valid", "x[!is.na(x)]");
        writeEmptyGuard();
        writer.beginBlock("list(");
        writer.line("valid = length(valid),");
        writer.line("missing = length(x) - length(valid),");
        writer.line("true = sum(valid),");
        writer.line("false = sum(!valid)");
        writer.endBlock(")");
        writer.endBlock();
        writer.blank();
    }
}

void RScriptGenerator::writeColumnVariables(RScriptWriter& writer) const {
    const std::vector<std::string> names = variableNames(_fileReport);
    for (qsizetype i = 0; i < _fileReport.data.size(); ++i) {
        const auto& column = _fileReport.data[i];
        writer.assign(names[i], statsFunction(statsKind(column.type)) + "(" + columnRef(column) + ")");
    }
    writer.blank();
}

void RScriptGenerator::writePrintOutputs(RScriptWriter& writer) const {
    writer.line("print(fileSummary)");
    const std::vector<std::string> names = variableNames(_fileReport);
    for (qsizetype i = 0; i < _fileReport.data.size(); ++i) {
        const auto& column = _fileReport.data[i];
        const std::string title = "Column " + std::to_string(column.position + 1) + ": " + column.name.toStdString();
        writer.line("cat(\"\\n\", " + RScriptWriter::quote(title) + ", \"\\n\", sep = \"\")");
        writer.line("str(" + names[i] + ")");
    }
}

}  // namespace plg::rscript
