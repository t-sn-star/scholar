#pragma once

#include "viewmodels/DashboardViewModel.h"

#include <QWidget>

class QGridLayout;

class StatsView : public QWidget
{
    Q_OBJECT

public:
    explicit StatsView(QWidget *parent = nullptr);
    void setStats(const DashboardStats &stats);

private:
    QGridLayout *m_grid = nullptr;
    QList<QWidget *> m_cards;

    QWidget *createCard(const QString &label, const QString &value, const QString &detail);
};
