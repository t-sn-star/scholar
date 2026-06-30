#include "widgets/ScholarshipCard.h"

#include "database/DatabaseManager.h"

#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QDesktopServices>
#include <QGridLayout>
#include <QGuiApplication>
#include <QLabel>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>

ScholarshipCard::ScholarshipCard(const Scholarship &scholarship, ScholarshipService *service, bool compact, QWidget *parent)
    : QFrame(parent)
    , m_scholarship(scholarship)
    , m_service(service)
{
    setObjectName("Card");
    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);

    auto *top = new QGridLayout;
    auto *logo = new QLabel(scholarship.logo.isEmpty() ? "S" : scholarship.logo.left(2).toUpper());
    logo->setAlignment(Qt::AlignCenter);
    logo->setFixedSize(42, 42);
    logo->setStyleSheet("border-radius: 10px; background: #dbeafe; color: #1d4ed8; font-weight: 700;");

    auto *title = new QLabel(scholarship.name);
    title->setWordWrap(true);
    QFont titleFont = title->font();
    titleFont.setBold(true);
    titleFont.setPointSize(titleFont.pointSize() + 1);
    title->setFont(titleFont);

    auto *meta = new QLabel(scholarship.organization + " | " + scholarship.country);
    meta->setObjectName("Muted");

    auto *badge = new QLabel(m_service->displayStatus(scholarship));
    badge->setAlignment(Qt::AlignCenter);
    badge->setStyleSheet(QString("border-radius: 8px; padding: 4px 8px; color: white; background: %1; font-weight: 600;").arg(m_service->statusColor(scholarship).name()));

    top->addWidget(logo, 0, 0, 2, 1);
    top->addWidget(title, 0, 1);
    top->addWidget(meta, 1, 1);
    top->addWidget(badge, 0, 2, 2, 1, Qt::AlignTop);
    top->setColumnStretch(1, 1);
    layout->addLayout(top);

    auto *description = new QLabel(scholarship.description);
    description->setWordWrap(true);
    description->setObjectName("Muted");
    layout->addWidget(description);

    auto *facts = new QLabel(QString("%1 %2 | Deadline %3 | %4 days left | CGPA %5")
                                 .arg(QString::number(scholarship.amount, 'f', 0), scholarship.currency, scholarship.closingDate.toString("MMM d, yyyy"))
                                 .arg(scholarship.daysRemaining())
                                 .arg(scholarship.cgpaRequirement, 0, 'f', 1));
    facts->setWordWrap(true);
    layout->addWidget(facts);

    auto *eligibility = new QLabel("Eligibility: " + scholarship.eligibility);
    eligibility->setWordWrap(true);
    eligibility->setObjectName("Muted");
    layout->addWidget(eligibility);

    if (!compact) {
        auto *period = new QLabel(QString("Application period: %1 to %2 | Results: %3")
                                      .arg(scholarship.openingDate.toString("MMM d, yyyy"), scholarship.closingDate.toString("MMM d, yyyy"), scholarship.resultDate.toString("MMM d, yyyy")));
        period->setObjectName("Muted");
        period->setWordWrap(true);
        layout->addWidget(period);

        auto *progress = new QComboBox;
        progress->addItems({"Interested", "Preparing", "Documents Ready", "Essay Writing", "Recommendation Letters", "Ready to Submit", "Submitted", "Under Review", "Interview", "Selected", "Rejected", "Waitlisted", "Completed"});
        progress->setCurrentText(scholarship.progressStatus);
        layout->addWidget(progress);
        connect(progress, &QComboBox::currentTextChanged, this, [this](const QString &status) {
            m_service->updateProgress(m_scholarship.id, status);
            emit changed();
        });

        layout->addWidget(buildChecklist());
    }

    auto *actions = new QGridLayout;
    auto *apply = new QPushButton("Apply");
    apply->setObjectName("PrimaryButton");
    auto *website = new QPushButton("Official Website");
    auto *markApplied = new QPushButton("Mark Applied");
    auto *bookmark = new QPushButton(scholarship.bookmarked ? "Bookmarked" : "Bookmark");
    bookmark->setCheckable(true);
    bookmark->setChecked(scholarship.bookmarked);
    auto *share = new QPushButton("Share");

    actions->addWidget(apply, 0, 0);
    actions->addWidget(website, 0, 1);
    actions->addWidget(markApplied, 0, 2);
    actions->addWidget(bookmark, 0, 3);
    actions->addWidget(share, 0, 4);
    layout->addLayout(actions);

    connect(apply, &QPushButton::clicked, this, [this]() {
        QDesktopServices::openUrl(QUrl(m_scholarship.applicationLink));
    });
    connect(website, &QPushButton::clicked, this, [this]() {
        QDesktopServices::openUrl(QUrl(m_scholarship.officialWebsite));
    });
    connect(markApplied, &QPushButton::clicked, this, [this]() {
        m_service->markApplied(m_scholarship.id);
        emit changed();
    });
    connect(bookmark, &QPushButton::toggled, this, [this, bookmark](bool checked) {
        bookmark->setText(checked ? "Bookmarked" : "Bookmark");
        m_service->setBookmarked(m_scholarship.id, checked, "Dream Scholarships");
        emit changed();
    });
    connect(share, &QPushButton::clicked, this, [this]() {
        QGuiApplication::clipboard()->setText(m_scholarship.name + " - " + m_scholarship.applicationLink);
    });
}

QWidget *ScholarshipCard::buildChecklist()
{
    auto *container = new QWidget;
    auto *layout = new QGridLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setHorizontalSpacing(10);
    layout->setVerticalSpacing(6);

    const QMap<QString, bool> checklist = DatabaseManager::instance().checklistFor(m_scholarship.id);
    int index = 0;
    for (auto it = checklist.cbegin(); it != checklist.cend(); ++it) {
        auto *check = new QCheckBox(it.key());
        check->setChecked(it.value());
        layout->addWidget(check, index / 3, index % 3);
        connect(check, &QCheckBox::toggled, this, [this, document = it.key()](bool checked) {
            m_service->setChecklistItem(m_scholarship.id, document, checked);
            emit changed();
        });
        ++index;
    }
    return container;
}
