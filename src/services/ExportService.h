#pragma once

#include "models/Profile.h"
#include "models/Scholarship.h"

#include <QObject>

class ExportService : public QObject
{
    Q_OBJECT

public:
    explicit ExportService(QObject *parent = nullptr);

    bool exportCsv(const QString &path, const QList<Scholarship> &scholarships) const;
    bool exportJson(const QString &path, const QList<Scholarship> &scholarships, const Profile &profile) const;
    bool exportExcelXml(const QString &path, const QList<Scholarship> &scholarships) const;
    bool exportPdf(const QString &path, const QList<Scholarship> &scholarships, const Profile &profile) const;
};
