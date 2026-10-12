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
    static void createReport(const api::FileReport& report, QTextDocument& document) ;

    // html limited to the subset QTextDocument supports
    static QString createHtml(const api::FileReport& report) ;

    Generator(const Generator&) = delete;

    Generator(Generator&&) noexcept = default;

    Generator& operator=(const Generator&) = delete;

    Generator& operator=(Generator&&) noexcept = delete;

   private:
    static QString generateHeader(const api::FileReport& report) ;

    static QString generateColumns(const QVector<api::ColumnReport>& data) ;

    static QString generateSingleColumn(const api::ColumnReport& data) ;

    static QString generateFooter(const api::FileReport& report);
};

}  // namespace plg::report

#endif  // DTP_GENERATOR_H
