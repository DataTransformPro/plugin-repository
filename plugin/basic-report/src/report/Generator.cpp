#include "Generator.h"

#include <QDateTime>
#include <QFile>
#include <QLocale>
#include <QTextDocument>
#include <filesystem>
#include <system_error>

namespace plg::report {

namespace {

// ColumnReport::data keys excluded from "Stats / Values"; all other keys are listed there
const QString validKey = QStringLiteral("valid");
const QString missingKey = QStringLiteral("missing");
const QString freqsKey = QStringLiteral("freqs");

QString toHtml(const QString& text) {
    return text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
}

// report.css is compiled into the plugin as a Qt resource (see CMakeLists.txt)
QString styleSheet() {
    QFile file(QStringLiteral(":/basic-report/report.css"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }
    return QString::fromUtf8(file.readAll());
}

// numeric text gets the locale's thousands separator and loses trailing zeros after the decimal point;
// anything else is returned unchanged
QString formatValue(const QLocale& locale, const QString& text) {
    bool ok = false;
    const qlonglong integer = text.toLongLong(&ok);
    if (ok) {
        return locale.toString(integer);
    }
    const double real = text.toDouble(&ok);
    if (ok) {
        return locale.toString(real, 'f', QLocale::FloatingPointShortest);
    }
    return text;
}

// the locale's short date/time format, with seconds added when it has none
QString dateTimeFormat(const QLocale& locale) {
    QString format = locale.dateTimeFormat(QLocale::ShortFormat);
    if (!format.contains(QStringLiteral("ss"))) {
        format.replace(QStringLiteral("mm"), QStringLiteral("mm:ss"));
    }
    return format;
}

QString headerRow(const QString& label, const QString& value) {
    return QStringLiteral("<tr><td><b>%1</b></td><td>%2</td></tr>\n").arg(label, value);
}

}  // namespace

void Generator::createReport(const api::FileReport& report, QTextDocument& document) {
    document.setHtml(createHtml(report));
}

QString Generator::createHtml(const api::FileReport& report) {
    return QStringLiteral("<html><head><style>\n") + styleSheet() + QStringLiteral("</style></head><body>\n") +
           generateHeader(report) + generateColumns(report.data) + generateFooter(report) + QStringLiteral("</body></html>\n");
}

QString Generator::generateHeader(const api::FileReport& report) {
    const QLocale locale;
    const QString fileName = QString::fromStdString(std::filesystem::path(report.path.toStdString()).filename().string());

    QString header = QStringLiteral("<h2>%1</h2>\n").arg(fileName.toHtmlEscaped());
    header.append(QStringLiteral("<table class=\"summary\" cellspacing=\"0\">\n"));
    header.append(headerRow(QStringLiteral("Report Created"),
                            locale.toString(QDateTime::currentDateTime(), dateTimeFormat(locale)).toHtmlEscaped()));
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
                                    .arg(locale.formattedDataSize(static_cast<qint64>(size), 1, QLocale::DataSizeTraditionalFormat),
                                         locale.toString(static_cast<qulonglong>(size)))));
    }
    header.append(QStringLiteral("</table>\n"));
    return header;
}

QString Generator::generateColumns(const QVector<api::ColumnReport>& data) {
    QString table = QStringLiteral(
        "<table class=\"columns\" cellspacing=\"0\">\n"
        "<thead><tr>"
        "<th>No</th><th>Variable</th><th>Data Type</th><th>Stats / Values</th>"
        "</tr></thead>\n<tbody>\n");
    for (const auto& column : data) {
        table.append(generateSingleColumn(column));
    }
    table.append(QStringLiteral("</tbody>\n</table>\n"));
    return table;
}

QString Generator::generateSingleColumn(const api::ColumnReport& data) {
    const QLocale locale;
    QStringList stats;
    for (const auto& [key, value] : data.data.asKeyValueRange()) {
        if (key == validKey || key == missingKey || key == freqsKey) {
            continue;
        }
        stats.append(toHtml(key + QStringLiteral(" : ") + formatValue(locale, value)));
    }

    return QStringLiteral("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td></tr>\n")
        .arg(locale.toString(data.position + 1), data.name.toHtmlEscaped(), data.type.toHtmlEscaped(), stats.join(QStringLiteral("<br>")));
}

QString Generator::generateFooter(const api::FileReport& report) {
    return {};
}
}  // namespace plg::report
