#pragma once

#include "models/Profile.h"
#include "models/Scholarship.h"

#include <QSqlDatabase>
#include <QStringList>

class DatabaseManager
{
public:
    static DatabaseManager &instance();

    bool initialize();
    bool profileExists() const;
    Profile loadProfile() const;
    bool saveProfile(const Profile &profile);

    QList<Scholarship> scholarships() const;
    QList<Scholarship> scholarshipsForDate(const QDate &date) const;
    Scholarship scholarshipById(int id) const;

    bool updateProgress(int scholarshipId, const QString &status);
    bool setBookmarked(int scholarshipId, bool bookmarked, const QString &folder = QString());
    bool setChecklistItem(int scholarshipId, const QString &document, bool completed);
    QMap<QString, bool> checklistFor(int scholarshipId) const;
    QStringList favoriteFolders() const;

    QString databasePath() const;

private:
    DatabaseManager() = default;

    bool createSchema();
    bool seedIfNeeded();
    Scholarship scholarshipFromQuery(const QSqlQuery &query) const;
    QStringList listForScholarship(int scholarshipId, const QString &table, const QString &column) const;
    QSqlDatabase db() const;

    QString m_connectionName = "scholarsync";
    QString m_databasePath;
};
