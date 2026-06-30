#include "viewmodels/DashboardViewModel.h"

#include <QSet>

DashboardViewModel::DashboardViewModel(ScholarshipService *service, QObject *parent)
    : QObject(parent)
    , m_service(service)
{
    connect(m_service, &ScholarshipService::dataChanged, this, &DashboardViewModel::refreshed);
}

void DashboardViewModel::setProfile(const Profile &profile)
{
    m_profile = profile;
    emit refreshed();
}

void DashboardViewModel::setFilter(const ScholarshipFilter &filter)
{
    m_filter = filter;
    emit refreshed();
}

Profile DashboardViewModel::profile() const
{
    return m_profile;
}

ScholarshipFilter DashboardViewModel::filter() const
{
    return m_filter;
}

QList<Scholarship> DashboardViewModel::scholarships() const
{
    return m_service->filtered(m_filter, m_profile);
}

QList<Scholarship> DashboardViewModel::recommendations() const
{
    QList<Scholarship> recs = m_service->recommendations(m_profile);
    if (!m_filter.search.isEmpty() || !m_filter.country.isEmpty() || !m_filter.degree.isEmpty() || !m_filter.funding.isEmpty() || !m_filter.status.isEmpty() || m_filter.bookmarkedOnly) {
        QSet<int> allowed;
        for (const Scholarship &item : scholarships()) {
            allowed.insert(item.id);
        }
        QList<Scholarship> filteredRecs;
        for (const Scholarship &item : recs) {
            if (allowed.contains(item.id)) {
                filteredRecs.append(item);
            }
        }
        return filteredRecs;
    }
    return recs;
}

QList<Scholarship> DashboardViewModel::todaysScholarships() const
{
    const QDate today = QDate::currentDate();
    QList<Scholarship> items;
    for (const Scholarship &scholarship : scholarships()) {
        if (scholarship.openingDate == today || scholarship.closingDate == today || scholarship.resultDate == today) {
            items.append(scholarship);
        }
    }
    return items;
}

QList<Scholarship> DashboardViewModel::deadlinesThisWeek() const
{
    const QDate today = QDate::currentDate();
    QList<Scholarship> items;
    for (const Scholarship &scholarship : scholarships()) {
        if (scholarship.closingDate >= today && scholarship.closingDate <= today.addDays(7)) {
            items.append(scholarship);
        }
    }
    return items;
}

DashboardStats DashboardViewModel::stats() const
{
    DashboardStats value;
    QSet<QString> countries;
    const QDate today = QDate::currentDate();
    const QList<Scholarship> all = m_service->all();
    value.total = all.size();

    for (const Scholarship &scholarship : all) {
        if (m_service->isEligible(scholarship, m_profile)) {
            ++value.eligible;
            if (scholarship.closingDate >= today) {
                value.fundingPotential += scholarship.amount;
            }
        }
        if (scholarship.progressStatus == "Submitted" || scholarship.progressStatus == "Under Review" || scholarship.progressStatus == "Interview" || scholarship.progressStatus == "Selected" || scholarship.progressStatus == "Rejected" || scholarship.progressStatus == "Waitlisted" || scholarship.progressStatus == "Completed") {
            ++value.applied;
            countries.insert(scholarship.country);
        }
        if (scholarship.progressStatus == "Rejected") {
            ++value.rejected;
        }
        if (scholarship.progressStatus == "Selected" || scholarship.progressStatus == "Completed") {
            ++value.accepted;
        }
        if (scholarship.bookmarked) {
            ++value.bookmarked;
        }
        if (scholarship.closingDate.year() == today.year() && scholarship.closingDate.month() == today.month()) {
            ++value.deadlinesThisMonth;
        }
    }
    value.countriesApplied = countries.size();
    return value;
}

QMap<QDate, QList<Scholarship>> DashboardViewModel::calendarItems() const
{
    QMap<QDate, QList<Scholarship>> map;
    for (const Scholarship &scholarship : scholarships()) {
        map[scholarship.openingDate].append(scholarship);
        map[scholarship.closingDate].append(scholarship);
        map[scholarship.resultDate].append(scholarship);
    }
    return map;
}
