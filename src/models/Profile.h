#pragma once

#include <QDate>
#include <QString>
#include <QStringList>

struct Profile
{
    int id = 0;
    QString nickname;
    QDate dateOfBirth;
    QString gender;
    QString country;
    QString stateProvince;
    QString citizenship;
    QString nationality;
    QString university;
    QString educationLevel;
    QStringList degrees;
    QString preferredDestination;
    QStringList categories;

    int ageOn(const QDate &date = QDate::currentDate()) const
    {
        if (!dateOfBirth.isValid()) {
            return 0;
        }
        int age = date.year() - dateOfBirth.year();
        if (QDate(date.year(), dateOfBirth.month(), dateOfBirth.day()) > date) {
            --age;
        }
        return age;
    }
};
