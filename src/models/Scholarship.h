#pragma once

#include <QDate>
#include <QString>
#include <QStringList>

struct Scholarship
{
    int id = 0;
    QString name;
    QString country;
    QString organization;
    QString officialWebsite;
    QDate openingDate;
    QDate closingDate;
    QDate resultDate;
    double amount = 0.0;
    QString currency;
    QString eligibility;
    int minAge = 0;
    int maxAge = 0;
    QString genderRequirement;
    QStringList degreeRequirements;
    double cgpaRequirement = 0.0;
    QStringList requiredDocuments;
    QString description;
    QStringList tags;
    QString logo;
    QString applicationLink;
    QString status;
    QString progressStatus = "Interested";
    bool bookmarked = false;
    QString bookmarkFolder;

    int daysRemaining(const QDate &today = QDate::currentDate()) const
    {
        return today.daysTo(closingDate);
    }
};
