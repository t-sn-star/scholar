#pragma once

#include "models/Scholarship.h"
#include "services/ScholarshipService.h"

#include <QWidget>

class QTableWidget;

class TrackerWidget : public QWidget
{
    Q_OBJECT

public:
    explicit TrackerWidget(ScholarshipService *service, QWidget *parent = nullptr);
    void setScholarships(const QList<Scholarship> &scholarships);

signals:
    void changed();

private:
    ScholarshipService *m_service = nullptr;
    QTableWidget *m_table = nullptr;
};
