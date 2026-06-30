#pragma once

#include "models/Profile.h"
#include "models/Scholarship.h"

#include <QObject>

struct ScholarshipFilter
{
    QString search;
    QString country;
    QString degree;
    QString funding;
    QString status;
    bool eligibleOnly = false;
    bool bookmarkedOnly = false;
};

class ScholarshipService : public QObject
{
    Q_OBJECT

public:
    explicit ScholarshipService(QObject *parent = nullptr);

    QList<Scholarship> all() const;
    QList<Scholarship> filtered(const ScholarshipFilter &filter, const Profile &profile) const;
    QList<Scholarship> recommendations(const Profile &profile) const;
    QList<Scholarship> forDate(const QDate &date, const ScholarshipFilter &filter, const Profile &profile) const;

    bool isEligible(const Scholarship &scholarship, const Profile &profile) const;
    QString matchExplanation(const Scholarship &scholarship, const Profile &profile) const;
    QString displayStatus(const Scholarship &scholarship) const;
    QColor statusColor(const Scholarship &scholarship) const;

public slots:
    void markApplied(int scholarshipId);
    void updateProgress(int scholarshipId, const QString &status);
    void setBookmarked(int scholarshipId, bool bookmarked, const QString &folder = QString());
    void setChecklistItem(int scholarshipId, const QString &document, bool completed);

signals:
    void dataChanged();
};
