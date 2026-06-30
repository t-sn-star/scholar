#include "widgets/TrackerWidget.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QHeaderView>
#include <QProgressBar>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {
QStringList statuses()
{
    return {"Interested", "Preparing", "Documents Ready", "Essay Writing", "Recommendation Letters", "Ready to Submit", "Submitted", "Under Review", "Interview", "Selected", "Rejected", "Waitlisted", "Completed"};
}

int progressFor(const QString &status)
{
    const int index = statuses().indexOf(status);
    if (index < 0) {
        return 0;
    }
    return static_cast<int>((index + 1) * 100.0 / statuses().size());
}
}

TrackerWidget::TrackerWidget(ScholarshipService *service, QWidget *parent)
    : QWidget(parent)
    , m_service(service)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_table = new QTableWidget;
    m_table->setColumnCount(6);
    m_table->setHorizontalHeaderLabels({"Scholarship", "Country", "Deadline", "Amount", "Progress", "Status"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->verticalHeader()->hide();
    m_table->setAlternatingRowColors(true);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    layout->addWidget(m_table);
}

void TrackerWidget::setScholarships(const QList<Scholarship> &scholarships)
{
    m_table->setRowCount(scholarships.size());
    const QStringList statusValues = statuses();
    for (int row = 0; row < scholarships.size(); ++row) {
        const Scholarship item = scholarships.at(row);
        m_table->setItem(row, 0, new QTableWidgetItem(item.name));
        m_table->setItem(row, 1, new QTableWidgetItem(item.country));
        m_table->setItem(row, 2, new QTableWidgetItem(item.closingDate.toString("yyyy-MM-dd")));
        m_table->setItem(row, 3, new QTableWidgetItem(QString::number(item.amount, 'f', 0) + " " + item.currency));

        auto *progress = new QProgressBar;
        progress->setRange(0, 100);
        progress->setValue(progressFor(item.progressStatus));
        progress->setTextVisible(true);
        m_table->setCellWidget(row, 4, progress);

        auto *combo = new QComboBox;
        combo->addItems(statusValues);
        combo->setCurrentText(item.progressStatus);
        m_table->setCellWidget(row, 5, combo);
        connect(combo, &QComboBox::currentTextChanged, this, [this, id = item.id](const QString &status) {
            m_service->updateProgress(id, status);
            emit changed();
        });
    }
}
