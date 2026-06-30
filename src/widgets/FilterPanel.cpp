#include "widgets/FilterPanel.h"

#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QSet>

FilterPanel::FilterPanel(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    m_country = new QComboBox;
    m_degree = new QComboBox;
    m_funding = new QComboBox;
    m_status = new QComboBox;
    m_eligible = new QCheckBox("Eligible");
    m_bookmarked = new QCheckBox("Bookmarked");

    m_country->setMinimumWidth(120);
    m_degree->setMinimumWidth(160);
    m_funding->setMinimumWidth(130);
    m_status->setMinimumWidth(140);

    m_status->addItems({"Any", "Applications Open", "Closing Soon", "Deadline Today", "Expired", "Results Expected", "Interested", "Preparing", "Documents Ready", "Essay Writing", "Recommendation Letters", "Ready to Submit", "Submitted", "Under Review", "Interview", "Selected", "Rejected", "Waitlisted", "Completed"});

    layout->addWidget(new QLabel("Filters"));
    layout->addWidget(m_country);
    layout->addWidget(m_degree);
    layout->addWidget(m_funding);
    layout->addWidget(m_status);
    layout->addWidget(m_eligible);
    layout->addWidget(m_bookmarked);
    layout->addStretch();

    const auto emitChanged = [this]() { emit changed(); };
    connect(m_country, &QComboBox::currentTextChanged, this, emitChanged);
    connect(m_degree, &QComboBox::currentTextChanged, this, emitChanged);
    connect(m_funding, &QComboBox::currentTextChanged, this, emitChanged);
    connect(m_status, &QComboBox::currentTextChanged, this, emitChanged);
    connect(m_eligible, &QCheckBox::toggled, this, emitChanged);
    connect(m_bookmarked, &QCheckBox::toggled, this, emitChanged);
}

ScholarshipFilter FilterPanel::filter(const QString &search) const
{
    ScholarshipFilter filter;
    filter.search = search;
    filter.country = m_country->currentText();
    filter.degree = m_degree->currentText();
    filter.funding = m_funding->currentText();
    filter.status = m_status->currentText();
    filter.eligibleOnly = m_eligible->isChecked();
    filter.bookmarkedOnly = m_bookmarked->isChecked();
    return filter;
}

void FilterPanel::setOptions(const QList<Scholarship> &scholarships)
{
    const QString country = m_country->currentText();
    const QString degree = m_degree->currentText();
    const QString funding = m_funding->currentText();

    QSet<QString> countries;
    QSet<QString> degrees;
    QSet<QString> fundingTags;
    for (const Scholarship &scholarship : scholarships) {
        countries.insert(scholarship.country);
        for (const QString &item : scholarship.degreeRequirements) {
            degrees.insert(item);
        }
        for (const QString &tag : scholarship.tags) {
            fundingTags.insert(tag);
        }
    }

    auto repopulate = [](QComboBox *combo, const QSet<QString> &values, const QString &previous) {
        combo->blockSignals(true);
        combo->clear();
        combo->addItem("Any");
        QStringList sorted = values.values();
        sorted.sort(Qt::CaseInsensitive);
        combo->addItems(sorted);
        int index = combo->findText(previous);
        combo->setCurrentIndex(index >= 0 ? index : 0);
        combo->blockSignals(false);
    };

    repopulate(m_country, countries, country);
    repopulate(m_degree, degrees, degree);
    repopulate(m_funding, fundingTags, funding);
}
