#include "services/ScholarshipService.h"

#include "database/DatabaseManager.h"

#include <QColor>

namespace {
bool containsAny(const QStringList &haystack, const QStringList &needles)
{
    for (const QString &needle : needles) {
        for (const QString &value : haystack) {
            if (value.compare("Any", Qt::CaseInsensitive) == 0 || value.contains(needle, Qt::CaseInsensitive) || needle.contains(value, Qt::CaseInsensitive)) {
                return true;
            }
        }
    }
    return false;
}
}

ScholarshipService::ScholarshipService(QObject *parent)
    : QObject(parent)
{
}

QList<Scholarship> ScholarshipService::all() const
{
    return DatabaseManager::instance().scholarships();
}

QList<Scholarship> ScholarshipService::filtered(const ScholarshipFilter &filter, const Profile &profile) const
{
    QList<Scholarship> results;
    const QString search = filter.search.trimmed();

    for (const Scholarship &scholarship : all()) {
        if (filter.eligibleOnly && !isEligible(scholarship, profile)) {
            continue;
        }
        if (filter.bookmarkedOnly && !scholarship.bookmarked) {
            continue;
        }
        if (!filter.country.isEmpty() && filter.country != "Any" && scholarship.country.compare(filter.country, Qt::CaseInsensitive) != 0) {
            continue;
        }
        if (!filter.degree.isEmpty() && filter.degree != "Any" && !containsAny(scholarship.degreeRequirements, {filter.degree})) {
            continue;
        }
        if (!filter.funding.isEmpty() && filter.funding != "Any" && !scholarship.tags.contains(filter.funding, Qt::CaseInsensitive)) {
            continue;
        }
        if (!filter.status.isEmpty() && filter.status != "Any" && displayStatus(scholarship).compare(filter.status, Qt::CaseInsensitive) != 0 && scholarship.progressStatus.compare(filter.status, Qt::CaseInsensitive) != 0) {
            continue;
        }
        if (!search.isEmpty()) {
            const QString bundle = scholarship.name + " " + scholarship.organization + " " + scholarship.country + " " + scholarship.currency + " " + scholarship.tags.join(' ') + " " + scholarship.description;
            if (!bundle.contains(search, Qt::CaseInsensitive)) {
                continue;
            }
        }
        results.append(scholarship);
    }

    return results;
}

QList<Scholarship> ScholarshipService::recommendations(const Profile &profile) const
{
    QList<Scholarship> results;
    for (const Scholarship &scholarship : all()) {
        if (isEligible(scholarship, profile)) {
            const bool destinationMatch = profile.preferredDestination == "Anywhere" || scholarship.country.compare(profile.preferredDestination, Qt::CaseInsensitive) == 0 || scholarship.country == "Europe" && profile.preferredDestination == "Europe";
            const bool categoryMatch = containsAny(scholarship.tags, profile.categories);
            const bool degreeMatch = containsAny(scholarship.degreeRequirements, profile.degrees);
            if (destinationMatch || categoryMatch || degreeMatch) {
                results.append(scholarship);
            }
        }
    }
    return results;
}

QList<Scholarship> ScholarshipService::forDate(const QDate &date, const ScholarshipFilter &filter, const Profile &profile) const
{
    QList<Scholarship> matches;
    for (const Scholarship &scholarship : filtered(filter, profile)) {
        if (scholarship.openingDate == date || scholarship.closingDate == date || scholarship.resultDate == date) {
            matches.append(scholarship);
        }
    }
    return matches;
}

bool ScholarshipService::isEligible(const Scholarship &scholarship, const Profile &profile) const
{
    const int age = profile.ageOn();
    if (scholarship.minAge > 0 && age > 0 && age < scholarship.minAge) {
        return false;
    }
    if (scholarship.maxAge > 0 && age > 0 && age > scholarship.maxAge) {
        return false;
    }
    if (!scholarship.genderRequirement.isEmpty() && scholarship.genderRequirement != "Any" && profile.gender != "Prefer not to say" && scholarship.genderRequirement.compare(profile.gender, Qt::CaseInsensitive) != 0) {
        return false;
    }
    if (!scholarship.degreeRequirements.isEmpty() && !containsAny(scholarship.degreeRequirements, profile.degrees) && !scholarship.degreeRequirements.contains(profile.educationLevel, Qt::CaseInsensitive)) {
        return false;
    }
    return true;
}

QString ScholarshipService::matchExplanation(const Scholarship &scholarship, const Profile &profile) const
{
    QStringList reasons;
    if (containsAny(scholarship.degreeRequirements, profile.degrees) || scholarship.degreeRequirements.contains(profile.educationLevel, Qt::CaseInsensitive)) {
        reasons << "degree fit";
    }
    if (profile.preferredDestination == "Anywhere" || scholarship.country.compare(profile.preferredDestination, Qt::CaseInsensitive) == 0 || scholarship.country == "Europe" && profile.preferredDestination == "Europe") {
        reasons << "destination match";
    }
    if (containsAny(scholarship.tags, profile.categories)) {
        reasons << "category preference";
    }
    if (scholarship.minAge > 0 || scholarship.maxAge > 0) {
        reasons << "age eligible";
    }
    return reasons.isEmpty() ? "Matches your profile" : "Recommended for " + reasons.join(", ");
}

QString ScholarshipService::displayStatus(const Scholarship &scholarship) const
{
    const QDate today = QDate::currentDate();
    if (scholarship.progressStatus == "Submitted" || scholarship.progressStatus == "Under Review" || scholarship.progressStatus == "Interview" || scholarship.progressStatus == "Selected" || scholarship.progressStatus == "Rejected" || scholarship.progressStatus == "Waitlisted" || scholarship.progressStatus == "Completed") {
        return scholarship.progressStatus;
    }
    if (scholarship.resultDate == today || scholarship.resultDate > today && scholarship.resultDate <= today.addDays(7)) {
        return "Results Expected";
    }
    if (scholarship.closingDate < today) {
        return "Expired";
    }
    if (scholarship.closingDate == today) {
        return "Deadline Today";
    }
    if (scholarship.closingDate <= today.addDays(7)) {
        return "Closing Soon";
    }
    if (scholarship.openingDate <= today && scholarship.closingDate >= today) {
        return scholarship.progressStatus == "Submitted" ? "Applied" : "Applications Open";
    }
    return "Upcoming";
}

QColor ScholarshipService::statusColor(const Scholarship &scholarship) const
{
    const QString status = displayStatus(scholarship);
    if (status == "Applications Open" || status == "Upcoming") {
        return QColor("#2563eb");
    }
    if (status == "Applied" || status == "Submitted" || status == "Under Review" || status == "Selected" || status == "Completed") {
        return QColor("#16a34a");
    }
    if (status == "Closing Soon") {
        return QColor("#d97706");
    }
    if (status == "Deadline Today" || status == "Rejected") {
        return QColor("#dc2626");
    }
    if (status == "Expired") {
        return QColor("#6b7280");
    }
    if (status == "Results Expected" || status == "Interview" || status == "Waitlisted") {
        return QColor("#7c3aed");
    }
    return QColor("#64748b");
}

void ScholarshipService::markApplied(int scholarshipId)
{
    updateProgress(scholarshipId, "Submitted");
}

void ScholarshipService::updateProgress(int scholarshipId, const QString &status)
{
    if (DatabaseManager::instance().updateProgress(scholarshipId, status)) {
        emit dataChanged();
    }
}

void ScholarshipService::setBookmarked(int scholarshipId, bool bookmarked, const QString &folder)
{
    if (DatabaseManager::instance().setBookmarked(scholarshipId, bookmarked, folder)) {
        emit dataChanged();
    }
}

void ScholarshipService::setChecklistItem(int scholarshipId, const QString &document, bool completed)
{
    if (DatabaseManager::instance().setChecklistItem(scholarshipId, document, completed)) {
        emit dataChanged();
    }
}
