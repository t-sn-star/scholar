#include "widgets/StatsView.h"

#include <QFrame>
#include <QGridLayout>
#include <QLabel>
#include <QVBoxLayout>

StatsView::StatsView(QWidget *parent)
    : QWidget(parent)
{
    m_grid = new QGridLayout(this);
    m_grid->setContentsMargins(0, 0, 0, 0);
    m_grid->setSpacing(10);
}

void StatsView::setStats(const DashboardStats &stats)
{
    qDeleteAll(m_cards);
    m_cards.clear();

    const QList<QPair<QString, QString>> values = {
        {"Total", QString::number(stats.total)},
        {"Eligible", QString::number(stats.eligible)},
        {"Applied", QString::number(stats.applied)},
        {"Accepted", QString::number(stats.accepted)},
        {"Bookmarks", QString::number(stats.bookmarked)},
        {"This Month", QString::number(stats.deadlinesThisMonth)},
        {"Funding", QString::number(stats.fundingPotential, 'f', 0)},
        {"Countries", QString::number(stats.countriesApplied)}
    };

    int index = 0;
    for (const auto &entry : values) {
        QWidget *card = createCard(entry.first, entry.second, index == 6 ? "eligible potential" : "tracked");
        m_cards.append(card);
        m_grid->addWidget(card, index / 4, index % 4);
        ++index;
    }
}

QWidget *StatsView::createCard(const QString &label, const QString &value, const QString &detail)
{
    auto *frame = new QFrame;
    frame->setObjectName("StatCard");
    auto *layout = new QVBoxLayout(frame);
    layout->setSpacing(2);
    auto *title = new QLabel(label);
    title->setObjectName("Muted");
    auto *number = new QLabel(value);
    QFont font = number->font();
    font.setPointSize(font.pointSize() + 10);
    font.setBold(true);
    number->setFont(font);
    auto *sub = new QLabel(detail);
    sub->setObjectName("Muted");
    layout->addWidget(title);
    layout->addWidget(number);
    layout->addWidget(sub);
    return frame;
}
