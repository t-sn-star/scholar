#pragma once

#include "models/Profile.h"
#include "models/Scholarship.h"
#include "services/ScholarshipService.h"

#include <QWidget>

class QLabel;
class QVBoxLayout;

class DayPanel : public QWidget
{
    Q_OBJECT

public:
    explicit DayPanel(ScholarshipService *service, QWidget *parent = nullptr);
    void setProfile(const Profile &profile);
    void setDay(const QDate &date, const QList<Scholarship> &scholarships);

signals:
    void changed();

private:
    ScholarshipService *m_service = nullptr;
    Profile m_profile;
    QLabel *m_title = nullptr;
    QLabel *m_subtitle = nullptr;
    QVBoxLayout *m_list = nullptr;
};
