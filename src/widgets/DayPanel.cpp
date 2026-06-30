#include "widgets/DayPanel.h"

#include "widgets/ScholarshipCard.h"

#include <QLabel>
#include <QScrollArea>
#include <QVBoxLayout>

DayPanel::DayPanel(ScholarshipService *service, QWidget *parent)
    : QWidget(parent)
    , m_service(service)
{
    setObjectName("Panel");
    setMinimumWidth(360);
    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(12);

    m_title = new QLabel("Select a day");
    m_title->setObjectName("SectionTitle");
    m_subtitle = new QLabel("Scholarships and reminders appear here.");
    m_subtitle->setObjectName("Muted");
    m_subtitle->setWordWrap(true);
    layout->addWidget(m_title);
    layout->addWidget(m_subtitle);

    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    auto *content = new QWidget;
    m_list = new QVBoxLayout(content);
    m_list->setAlignment(Qt::AlignTop);
    scroll->setWidget(content);
    layout->addWidget(scroll, 1);
}

void DayPanel::setProfile(const Profile &profile)
{
    m_profile = profile;
}

void DayPanel::setDay(const QDate &date, const QList<Scholarship> &scholarships)
{
    m_title->setText(date.toString("dddd, MMMM d"));
    m_subtitle->setText(QString::number(scholarships.size()) + " scholarship events");

    while (QLayoutItem *item = m_list->takeAt(0)) {
        delete item->widget();
        delete item;
    }

    if (scholarships.isEmpty()) {
        auto *empty = new QLabel("No openings, deadlines, or result dates on this day.");
        empty->setObjectName("Muted");
        empty->setWordWrap(true);
        m_list->addWidget(empty);
        return;
    }

    for (const Scholarship &scholarship : scholarships) {
        auto *card = new ScholarshipCard(scholarship, m_service, false);
        auto *why = new QLabel(m_service->matchExplanation(scholarship, m_profile));
        why->setObjectName("Muted");
        why->setWordWrap(true);
        card->layout()->addWidget(why);
        connect(card, &ScholarshipCard::changed, this, &DayPanel::changed);
        m_list->addWidget(card);
    }
}
