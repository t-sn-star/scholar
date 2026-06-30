#pragma once

#include "services/ScholarshipService.h"

#include <QWidget>

class QCheckBox;
class QComboBox;

class FilterPanel : public QWidget
{
    Q_OBJECT

public:
    explicit FilterPanel(QWidget *parent = nullptr);
    ScholarshipFilter filter(const QString &search) const;
    void setOptions(const QList<Scholarship> &scholarships);

signals:
    void changed();

private:
    QComboBox *m_country = nullptr;
    QComboBox *m_degree = nullptr;
    QComboBox *m_funding = nullptr;
    QComboBox *m_status = nullptr;
    QCheckBox *m_eligible = nullptr;
    QCheckBox *m_bookmarked = nullptr;
};
