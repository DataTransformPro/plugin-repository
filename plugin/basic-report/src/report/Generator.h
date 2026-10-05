#ifndef DTP_GENERATOR_H
#define DTP_GENERATOR_H
#include "dtp/model/FileReport.h"
#include <QVector>

class QTextDocument;

namespace plg::report {

class Generator {
   public:
    Generator() = default;
    ~Generator() = default;

    // fills document with the html report built by createHtml
    void createReport(const api::FileReport& report, QTextDocument& document) const;

    // html limited to the subset QTextDocument supports
    QString createHtml(const api::FileReport& report) const;

    Generator(const Generator&) = delete;

    Generator(Generator&&) noexcept = default;

    Generator& operator=(const Generator&) = delete;

    Generator& operator=(Generator&&) noexcept = delete;

   private:
    QString generateHeader(const api::FileReport& report) const;

    QString generateColumns(const QVector<api::ColumnReport>& data) const;

    QString generateSingleColumn(const api::ColumnReport& data) const;

    static QString generateFooter(const api::FileReport& report) ;
};

}  // namespace plg::report

#endif  // DTP_GENERATOR_H
