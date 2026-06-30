#include "widgets/MainWindow.h"

#include "database/DatabaseManager.h"
#include "widgets/CalendarWidget.h"
#include "widgets/DayPanel.h"
#include "widgets/FilterPanel.h"
#include "widgets/ScholarshipCard.h"
#include "widgets/StatsView.h"
#include "widgets/TrackerWidget.h"

#include <QApplication>
#include <QButtonGroup>
#include <QDesktopServices>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QShortcut>
#include <QSplitter>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QTime>
#include <QUrl>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_viewModel(&m_scholarshipService, this)
{
    m_profile = DatabaseManager::instance().loadProfile();
    m_viewModel.setProfile(m_profile);
    m_themeService.apply(*qApp, ThemeService::Light);

    setWindowTitle("ScholarSync");
    resize(1440, 920);
    setMinimumSize(1100, 720);

    m_root = new QWidget;
    m_root->setObjectName("AppRoot");
    auto *rootLayout = new QHBoxLayout(m_root);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    rootLayout->addWidget(buildSidebar());

    m_stack = new QStackedWidget;
    m_stack->addWidget(buildHomePage());
    m_stack->addWidget(buildTrackerPage());
    m_stack->addWidget(buildFavoritesPage());
    m_stack->addWidget(buildSettingsPage());
    rootLayout->addWidget(m_stack, 1);

    setCentralWidget(m_root);

    connect(&m_viewModel, &DashboardViewModel::refreshed, this, &MainWindow::refresh);
    connect(&m_scholarshipService, &ScholarshipService::dataChanged, this, &MainWindow::refresh);
    connect(m_search, &QLineEdit::textChanged, this, &MainWindow::updateFilter);
    connect(m_filters, &FilterPanel::changed, this, &MainWindow::updateFilter);
    connect(m_calendar, &QCalendarWidget::selectionChanged, this, [this]() {
        selectDate(m_calendar->selectedDate());
    });
    connect(m_dayPanel, &DayPanel::changed, this, &MainWindow::refresh);
    connect(m_tracker, &TrackerWidget::changed, this, &MainWindow::refresh);

    new QShortcut(QKeySequence::Find, this, [this]() {
        m_search->setFocus();
        m_search->selectAll();
    });
    new QShortcut(QKeySequence("Ctrl+1"), this, [this]() { switchPage(0); });
    new QShortcut(QKeySequence("Ctrl+2"), this, [this]() { switchPage(1); });
    new QShortcut(QKeySequence("Ctrl+3"), this, [this]() { switchPage(2); });
    new QShortcut(QKeySequence("Ctrl+4"), this, [this]() { switchPage(3); });

    refresh();
}

QWidget *MainWindow::buildSidebar()
{
    auto *sidebar = new QWidget;
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(230);
    auto *layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(16, 18, 16, 18);
    layout->setSpacing(10);

    auto *brand = new QLabel("ScholarSync");
    QFont brandFont = brand->font();
    brandFont.setPointSize(18);
    brandFont.setBold(true);
    brand->setFont(brandFont);
    layout->addWidget(brand);

    auto *tagline = new QLabel("Scholarship command center");
    tagline->setObjectName("Muted");
    layout->addWidget(tagline);
    layout->addSpacing(16);

    layout->addWidget(navButton("Home", 0));
    layout->addWidget(navButton("Application Tracker", 1));
    layout->addWidget(navButton("Favorites", 2));
    layout->addWidget(navButton("Settings", 3));
    layout->addStretch();

    auto *db = new QLabel("Offline SQLite enabled");
    db->setObjectName("Muted");
    db->setWordWrap(true);
    layout->addWidget(db);
    return sidebar;
}

QPushButton *MainWindow::navButton(const QString &text, int page)
{
    auto *button = new QPushButton(text);
    button->setCheckable(true);
    button->setMinimumHeight(40);
    button->setToolTip(text);
    if (page == 0) {
        button->setChecked(true);
    }
    m_navButtons.append(button);
    connect(button, &QPushButton::clicked, this, [this, page]() { switchPage(page); });
    return button;
}

QWidget *MainWindow::buildHomePage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);

    auto *top = new QHBoxLayout;
    m_greeting = new QLabel;
    m_greeting->setObjectName("Title");
    m_search = new QLineEdit;
    m_search->setPlaceholderText("Search scholarships, countries, funding, tags...");
    m_search->setMinimumWidth(360);
    top->addWidget(m_greeting, 1);
    top->addWidget(m_search);
    layout->addLayout(top);

    m_stats = new StatsView;
    layout->addWidget(m_stats);

    m_filters = new FilterPanel;
    layout->addWidget(m_filters);

    auto *insights = new QHBoxLayout;
    insights->setSpacing(12);
    insights->addWidget(buildListSection("Today's scholarships", &m_todayList));
    insights->addWidget(buildListSection("Deadlines this week", &m_weekList));
    insights->addWidget(buildListSection("Recommended", &m_recommendationList));
    layout->addLayout(insights);

    auto *splitter = new QSplitter;
    splitter->setChildrenCollapsible(false);
    m_calendar = new CalendarWidget(&m_scholarshipService);
    m_dayPanel = new DayPanel(&m_scholarshipService);
    m_dayPanel->setProfile(m_profile);
    splitter->addWidget(m_calendar);
    splitter->addWidget(m_dayPanel);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 1);
    layout->addWidget(splitter, 1);

    return page;
}

QWidget *MainWindow::buildListSection(const QString &title, QVBoxLayout **target)
{
    auto *frame = new QFrame;
    frame->setObjectName("Panel");
    auto *layout = new QVBoxLayout(frame);
    layout->setSpacing(8);
    auto *label = new QLabel(title);
    label->setObjectName("SectionTitle");
    layout->addWidget(label);
    *target = new QVBoxLayout;
    (*target)->setAlignment(Qt::AlignTop);
    layout->addLayout(*target);
    return frame;
}

QWidget *MainWindow::buildTrackerPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    auto *title = new QLabel("Application Tracker");
    title->setObjectName("Title");
    layout->addWidget(title);
    m_tracker = new TrackerWidget(&m_scholarshipService);
    layout->addWidget(m_tracker, 1);
    return page;
}

QWidget *MainWindow::buildFavoritesPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    auto *title = new QLabel("Favorites");
    title->setObjectName("Title");
    layout->addWidget(title);
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    auto *content = new QWidget;
    m_favoritesList = new QVBoxLayout(content);
    m_favoritesList->setAlignment(Qt::AlignTop);
    scroll->setWidget(content);
    layout->addWidget(scroll, 1);
    return page;
}

QWidget *MainWindow::buildSettingsPage()
{
    auto *page = new QWidget;
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);
    auto *title = new QLabel("Settings");
    title->setObjectName("Title");
    layout->addWidget(title);

    auto *themePanel = new QFrame;
    themePanel->setObjectName("Panel");
    auto *themeLayout = new QHBoxLayout(themePanel);
    auto *themeLabel = new QLabel("Theme");
    auto *light = new QPushButton("Light");
    auto *dark = new QPushButton("Dark");
    light->setCheckable(true);
    dark->setCheckable(true);
    light->setChecked(true);
    themeLayout->addWidget(themeLabel);
    themeLayout->addStretch();
    themeLayout->addWidget(light);
    themeLayout->addWidget(dark);
    layout->addWidget(themePanel);
    connect(light, &QPushButton::clicked, this, [this, light, dark]() {
        light->setChecked(true);
        dark->setChecked(false);
        m_themeService.apply(*qApp, ThemeService::Light);
    });
    connect(dark, &QPushButton::clicked, this, [this, light, dark]() {
        dark->setChecked(true);
        light->setChecked(false);
        m_themeService.apply(*qApp, ThemeService::Dark);
    });

    auto *exportPanel = new QFrame;
    exportPanel->setObjectName("Panel");
    auto *exportLayout = new QGridLayout(exportPanel);
    exportLayout->addWidget(new QLabel("Export data"), 0, 0);
    const QStringList kinds = {"CSV", "Excel", "JSON", "PDF"};
    for (int i = 0; i < kinds.size(); ++i) {
        auto *button = new QPushButton(kinds.at(i));
        exportLayout->addWidget(button, 0, i + 1);
        connect(button, &QPushButton::clicked, this, [this, kind = kinds.at(i)]() { exportData(kind); });
    }
    layout->addWidget(exportPanel);

    layout->addWidget(buildNotificationsSection());

    auto *backupPanel = new QFrame;
    backupPanel->setObjectName("Panel");
    auto *backupLayout = new QVBoxLayout(backupPanel);
    backupLayout->addWidget(new QLabel("Backup and restore"));
    m_databasePath = new QLabel(DatabaseManager::instance().databasePath());
    m_databasePath->setObjectName("Muted");
    m_databasePath->setWordWrap(true);
    backupLayout->addWidget(m_databasePath);
    auto *openFolder = new QPushButton("Open Database Folder");
    backupLayout->addWidget(openFolder);
    connect(openFolder, &QPushButton::clicked, this, []() {
        QFileInfo info(DatabaseManager::instance().databasePath());
        QDesktopServices::openUrl(QUrl::fromLocalFile(info.absolutePath()));
    });
    layout->addWidget(backupPanel);
    layout->addStretch();
    return page;
}

QWidget *MainWindow::buildNotificationsSection()
{
    auto *frame = new QFrame;
    frame->setObjectName("Panel");
    auto *layout = new QVBoxLayout(frame);
    auto *title = new QLabel("Reminders");
    title->setObjectName("SectionTitle");
    layout->addWidget(title);
    layout->addWidget(new QLabel("30 days, 14 days, 7 days, 3 days, tomorrow, today, and missed deadline reminders are highlighted in the calendar and day panel."));
    return frame;
}

void MainWindow::refresh()
{
    m_greeting->setText(greetingText());
    const QList<Scholarship> all = m_scholarshipService.all();
    m_filters->setOptions(all);
    m_stats->setStats(m_viewModel.stats());
    m_calendar->setItems(m_viewModel.calendarItems());
    m_tracker->setScholarships(m_viewModel.scholarships());
    populateCompactList(m_todayList, m_viewModel.todaysScholarships(), "No events today.");
    populateCompactList(m_weekList, m_viewModel.deadlinesThisWeek(), "No deadlines this week.");
    populateCompactList(m_recommendationList, m_viewModel.recommendations(), "Complete your profile to unlock recommendations.", true);
    populateFavorites();
    selectDate(m_selectedDate);
}

void MainWindow::updateFilter()
{
    m_viewModel.setFilter(m_filters->filter(m_search->text()));
}

void MainWindow::selectDate(const QDate &date)
{
    m_selectedDate = date;
    m_dayPanel->setDay(date, m_scholarshipService.forDate(date, m_viewModel.filter(), m_profile));
}

void MainWindow::populateCompactList(QVBoxLayout *layout, const QList<Scholarship> &scholarships, const QString &emptyText, bool recommendations)
{
    while (QLayoutItem *item = layout->takeAt(0)) {
        delete item->widget();
        delete item;
    }

    if (scholarships.isEmpty()) {
        auto *label = new QLabel(emptyText);
        label->setObjectName("Muted");
        label->setWordWrap(true);
        layout->addWidget(label);
        return;
    }

    const int limit = qMin(3, scholarships.size());
    for (int i = 0; i < limit; ++i) {
        const Scholarship item = scholarships.at(i);
        auto *label = new QLabel(item.name + "\n" + (recommendations ? m_scholarshipService.matchExplanation(item, m_profile) : item.closingDate.toString("MMM d") + " | " + m_scholarshipService.displayStatus(item)));
        label->setWordWrap(true);
        label->setObjectName("Muted");
        layout->addWidget(label);
    }
}

void MainWindow::populateFavorites()
{
    while (QLayoutItem *item = m_favoritesList->takeAt(0)) {
        delete item->widget();
        delete item;
    }

    QList<Scholarship> favorites;
    for (const Scholarship &item : m_scholarshipService.all()) {
        if (item.bookmarked) {
            favorites.append(item);
        }
    }

    if (favorites.isEmpty()) {
        auto *empty = new QLabel("Bookmarked scholarships and custom folders will appear here.");
        empty->setObjectName("Muted");
        empty->setWordWrap(true);
        m_favoritesList->addWidget(empty);
        return;
    }

    for (const Scholarship &item : favorites) {
        auto *card = new ScholarshipCard(item, &m_scholarshipService, true);
        connect(card, &ScholarshipCard::changed, this, &MainWindow::refresh);
        m_favoritesList->addWidget(card);
    }
}

void MainWindow::exportData(const QString &kind)
{
    const QString documents = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    const QString base = documents + "/scholarsync-export";
    QString path;
    bool ok = false;
    if (kind == "CSV") {
        path = QFileDialog::getSaveFileName(this, "Export CSV", base + ".csv", "CSV files (*.csv)");
        ok = !path.isEmpty() && m_exportService.exportCsv(path, m_viewModel.scholarships());
    } else if (kind == "Excel") {
        path = QFileDialog::getSaveFileName(this, "Export Excel", base + ".xls", "Excel XML (*.xls)");
        ok = !path.isEmpty() && m_exportService.exportExcelXml(path, m_viewModel.scholarships());
    } else if (kind == "JSON") {
        path = QFileDialog::getSaveFileName(this, "Export JSON", base + ".json", "JSON files (*.json)");
        ok = !path.isEmpty() && m_exportService.exportJson(path, m_viewModel.scholarships(), m_profile);
    } else if (kind == "PDF") {
        path = QFileDialog::getSaveFileName(this, "Export PDF", base + ".pdf", "PDF files (*.pdf)");
        ok = !path.isEmpty() && m_exportService.exportPdf(path, m_viewModel.scholarships(), m_profile);
    }

    if (!path.isEmpty()) {
        QMessageBox::information(this, "Export", ok ? "Export completed." : "Export failed.");
    }
}

void MainWindow::switchPage(int index)
{
    m_stack->setCurrentIndex(index);
    for (int i = 0; i < m_navButtons.size(); ++i) {
        m_navButtons.at(i)->setChecked(i == index);
    }
}

QString MainWindow::greetingText() const
{
    const int hour = QTime::currentTime().hour();
    QString greeting = "Good Evening";
    if (hour < 12) {
        greeting = "Good Morning";
    } else if (hour < 17) {
        greeting = "Good Afternoon";
    }
    return greeting + ", " + (m_profile.nickname.isEmpty() ? "Alex" : m_profile.nickname);
}
