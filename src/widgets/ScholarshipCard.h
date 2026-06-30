#pragma once

#include "models/Scholarship.h"
#include "services/ScholarshipService.h"

#include <QFrame>

class ScholarshipCard : public QFrame
{
    Q_OBJECT

public:
    explicit ScholarshipCard(const Scholarship &scholarship, ScholarshipService *service, bool compact = false, QWidget *parent = nullptr);

signals:
    void changed();

private:
    Scholarship m_scholarship;
    ScholarshipService *m_service = nullptr;

    QWidget *buildChecklist();
};
