#include "widgets/CalendarWidget.h"

#include <QPainter>
#include <QTextCharFormat>

CalendarWidget::CalendarWidget(ScholarshipService *service, QWidget *parent)
    : QCalendarWidget(parent)
    , m_service(service)
{
    setGridVisible(false);
    setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    setHorizontalHeaderFormat(QCalendarWidget::ShortDayNames);
    setMinimumHeight(520);
    setNavigationBarVisible(true);

    QTextCharFormat weekend;
    weekend.setForeground(QBrush(QColor("#64748b")));
    setWeekdayTextFormat(Qt::Saturday, weekend);
    setWeekdayTextFormat(Qt::Sunday, weekend);
}

void CalendarWidget::setItems(const QMap<QDate, QList<Scholarship>> &items)
{
    m_items = items;
    updateCells();
}

void CalendarWidget::paintCell(QPainter *painter, const QRect &rect, QDate date) const
{
    painter->save();
    const bool selected = date == selectedDate();
    const bool today = date == QDate::currentDate();
    const bool currentMonth = date.month() == monthShown() && date.year() == yearShown();

    QColor background = palette().color(QPalette::Base);
    if (!currentMonth) {
        background = palette().color(QPalette::AlternateBase);
    }
    if (selected) {
        background = QColor("#dbeafe");
    }

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(Qt::NoPen);
    painter->setBrush(background);
    painter->drawRoundedRect(rect.adjusted(3, 3, -3, -3), 8, 8);

    painter->setPen(today ? QColor("#2563eb") : palette().color(QPalette::Text));
    QFont dayFont = painter->font();
    dayFont.setBold(today || selected);
    painter->setFont(dayFont);
    painter->drawText(rect.adjusted(10, 8, -10, -8), Qt::AlignTop | Qt::AlignLeft, QString::number(date.day()));

    const QList<Scholarship> scholarships = m_items.value(date);
    if (!scholarships.isEmpty()) {
        const int maxDots = qMin(4, scholarships.size());
        int x = rect.left() + 10;
        const int y = rect.bottom() - 16;
        for (int i = 0; i < maxDots; ++i) {
            painter->setBrush(m_service->statusColor(scholarships.at(i)));
            painter->drawEllipse(QPoint(x + i * 12, y), 4, 4);
        }
        if (scholarships.size() > maxDots) {
            painter->setPen(QColor("#64748b"));
            painter->drawText(rect.adjusted(64, rect.height() - 25, -8, -6), Qt::AlignLeft, "+" + QString::number(scholarships.size() - maxDots));
        }
    }

    painter->restore();
}
