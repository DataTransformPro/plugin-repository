#include "Generator.h"

#include <QLocale>
#include <QTextDocument>
#include <filesystem>
#include <system_error>

namespace plg::report {

namespace {

// ColumnReport::data keys rendered in their own table cells; all other keys go to "Stats / Values"
const QString validKey = QStringLiteral("valid");
const QString missingKey = QStringLiteral("missing");
const QString freqsKey = QStringLiteral("freqs");

QString toHtml(const QString& text) {
    return text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
}

QString headerRow(const QString& label, const QString& value) {
    return QStringLiteral("<tr><td><b>%1</b></td><td>%2</td></tr>\n").arg(label, value);
}

}  // namespace

void Generator::createReport(const api::FileReport& report, QTextDocument& document) const {
    document.setHtml(createHtml(report));
}

QString Generator::createHtml(const api::FileReport& report) const {
    return QStringLiteral("<html><body>\n") + generateHeader(report) + generateColumns(report.data) +
           generateFooter(report) + QStringLiteral("</body></html>\n");
}

QString Generator::generateHeader(const api::FileReport& report) const {
    const QLocale locale;
    const QString fileName = QString::fromStdString(std::filesystem::path(report.path.toStdString()).filename().string());

    QString header = QStringLiteral("<h2>%1</h2>\n").arg(fileName.toHtmlEscaped());
    header.append(QStringLiteral("<table cellspacing=\"0\" cellpadding=\"3\">\n"));
    header.append(headerRow(QStringLiteral("Location"), report.path.toHtmlEscaped()));
    header.append(headerRow(QStringLiteral("Rows"), locale.toString(report.rows)));
    header.append(headerRow(QStringLiteral("Columns"), locale.toString(report.columns)));

    bool hasMissing = false;
    qulonglong missing = 0;
    for (const auto& column : report.data) {
        bool ok = false;
        const qulonglong value = column.data.value(missingKey).toULongLong(&ok);
        if (ok) {
            hasMissing = true;
            missing += value;
        }
    }
    if (hasMissing) {
        header.append(headerRow(QStringLiteral("Missing values"), locale.toString(missing)));
    }

    std::error_code error;
    const auto size = std::filesystem::file_size(report.path.toStdString(), error);
    if (!error) {
        header.append(headerRow(QStringLiteral("File size"),
                                QStringLiteral("%1 (%2 bytes)")
                                        .arg(locale.formattedDataSize(static_cast<qint64>(size), 1,
                                                                      QLocale::DataSizeTraditionalFormat),
                                             locale.toString(static_cast<qulonglong>(size)))));
    }
    header.append(QStringLiteral("</table>\n<br>\n"));
    return header;
}

QString Generator::generateColumns(const QVector<api::ColumnReport>& data) const {
    QString table = QStringLiteral(
            "<table border=\"1\" cellspacing=\"0\" cellpadding=\"6\" style=\"border-collapse: collapse;\">\n"
            "<thead><tr bgcolor=\"#eeeeee\">"
            "<th>No</th><th>Variable</th><th>Data Type</th><th>Stats / Values</th>"
            "<th>Freqs (% of Valid)</th><th>Valid</th><th>Missing</th>"
            "</tr></thead>\n<tbody>\n");
    for (const auto& column : data) {
        table.append(generateSingleColumn(column));
    }
    table.append(QStringLiteral("</tbody>\n</table>\n"));
    return table;
}

QString Generator::generateSingleColumn(const api::ColumnReport& data) const {
    QStringList stats;
    for (const auto& [key, value] : data.data.asKeyValueRange()) {
        if (key == validKey || key == missingKey || key == freqsKey) {
            continue;
        }
        stats.append(toHtml(key + QStringLiteral(" : ") + value));
    }

    return QStringLiteral("<tr valign=\"top\"><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td></tr>\n")
            .arg(QString::number(data.position + 1), data.name.toHtmlEscaped(), data.type.toHtmlEscaped(),
                 stats.join(QStringLiteral("<br>")), toHtml(data.data.value(freqsKey)),
                 toHtml(data.data.value(validKey)), toHtml(data.data.value(missingKey)));
}

QString Generator::generateFooter(const api::FileReport& report) {
    return {};
}
}  // namespace plg::report
