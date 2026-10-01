#ifndef DTP_GENERATOR_H
#define DTP_GENERATOR_H
#include "dtp/model/FileReport.h"
#include <QVector>

namespace plg::report {

class Generator {
    QString _header;
    QVector<QString> _columns;
    QString _footer;

   public:
    Generator() = default;
    ~Generator() = default;

    QString createReport(const api::FileReport& report);

    Generator(const Generator&) = delete;
    Generator(Generator&&) noexcept = default;
    Generator& operator=(const Generator&) = delete;
    Generator& operator=(Generator&&) noexcept = delete;

   private:
    void generateHeader(const api::FileReport& report);
    void generateColumns(const QVector<api::ColumnReport>& data);

    void generateSingleColumn(const api::ColumnReport& data);

    void generateFooter(const api::FileReport& report);

};

}  // namespace plg::report

#endif  // DTP_GENERATOR_H
