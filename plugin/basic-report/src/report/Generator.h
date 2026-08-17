#ifndef DTP_GENERATOR_H
#define DTP_GENERATOR_H
#include "dtp/model/FileReport.h"
#include <QString>
#include <QVector>

class Generator {
    QString _header;
    QVector<QString> _columns;
    QString _footer;

   public:
    Generator() = default;
    ~Generator() = default;

    QString createReport(const FileReport& report);

    Generator(const Generator&) = delete;
    Generator(Generator&&) noexcept = default;
    Generator& operator=(const Generator&) = delete;
    Generator& operator=(Generator&&) noexcept = delete;

   private:
    void generateHeader(const FileReport& report);
    void generateColumns(const QVector<ColumnReport>& data);
    void generateSingleColumn(const ColumnReport& data);
    void generateFooter(const FileReport& report);

};

#endif  // DTP_GENERATOR_H
