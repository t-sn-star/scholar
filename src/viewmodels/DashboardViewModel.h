#pragma once

#include "models/Profile.h"
#include "models/Scholarship.h"
#include "services/ScholarshipService.h"

#include <QObject>

struct DashboardStats
{
    int total = 0;
    int eligible = 0;
    int applied = 0;
    int rejected = 0;
    int accepted = 0;
    int bookmarked = 0;
    int deadlinesThisMonth = 0;
    double fundingPotential = 0.0;
    int countriesApplied = 0;
};

class DashboardViewModel : public QObject
{
    Q_OBJECT

public:
    explicit DashboardViewModel(ScholarshipService *service, QObject *parent = nullptr);

    void setProfile(const Profile &profile);
    void setFilter(const ScholarshipFilter &filter);

    Profile profile() const;
    ScholarshipFilter filter() const;
    QList<Scholarship> scholarships() const;
    QList<Scholarship> recommendations() const;
    QList<Scholarship> todaysScholarships() const;
    QList<Scholarship> deadlinesThisWeek() const;
    DashboardStats stats() const;
    QMap<QDate, QList<Scholarship>> calendarItems() const;

signals:
    void refreshed();

private:
    ScholarshipService *m_service = nullptr;
    Profile m_profile;
    ScholarshipFilter m_filter;
};
