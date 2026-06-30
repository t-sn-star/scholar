#pragma once

#include "models/Scholarship.h"
#include "services/ScholarshipService.h"

#include <QCalendarWidget>

class CalendarWidget : public QCalendarWidget
{
    Q_OBJECT

public:
    explicit CalendarWidget(ScholarshipService *service, QWidget *parent = nullptr);

    void setItems(const QMap<QDate, QList<Scholarship>> &items);

protected:
    void paintCell(QPainter *painter, const QRect &rect, QDate date) const override;

private:
    ScholarshipService *m_service = nullptr;
    QMap<QDate, QList<Scholarship>> m_items;
};
