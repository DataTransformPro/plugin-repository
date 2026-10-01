#include "Generator.h"
#include <QMap>
#include <iostream>

namespace plg::report {

QString Generator::createReport(const api::FileReport& report) {
    generateHeader(report);
    generateColumns(report.data);
    generateFooter(report);

    QString result = _header + "\n";
    for (const auto& column : _columns) {
        result.append(column).append("\n");
    }
    return result + _footer;
}

void Generator::generateHeader(const api::FileReport& report) {
    _header = "";
    _header.append(report.path).append("\n");
    _header.append("rows: ").append(QString::number(report.rows)).append("\n");
    _header.append("columns: ").append(QString::number(report.columns)).append("\n");
}

void Generator::generateColumns(const QVector<api::ColumnReport>& data) {
    for (const auto& column : data) {
        generateSingleColumn(column);
    }
}

void Generator::generateSingleColumn(const api::ColumnReport& data) {
    QString columnReport;
    for (auto [key, value] : data.data.asKeyValueRange()) {
        columnReport.append(key).append(": ").append(value).append("\n");
    }
    _columns.append(columnReport);
}

void Generator::generateFooter(const api::FileReport& report) {
    _footer = "";
}
}  // namespace plg::report
