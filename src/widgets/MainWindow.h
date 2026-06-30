#pragma once

#include "services/ExportService.h"
#include "services/ScholarshipService.h"
#include "services/ThemeService.h"
#include "viewmodels/DashboardViewModel.h"

#include <QMainWindow>

class CalendarWidget;
class DayPanel;
class FilterPanel;
class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class StatsView;
class TrackerWidget;
class QVBoxLayout;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void refresh();
    void updateFilter();
    void selectDate(const QDate &date);

private:
    ScholarshipService m_scholarshipService;
    DashboardViewModel m_viewModel;
    ThemeService m_themeService;
    ExportService m_exportService;
    Profile m_profile;

    QWidget *m_root = nullptr;
    QStackedWidget *m_stack = nullptr;
    QLineEdit *m_search = nullptr;
    QLabel *m_greeting = nullptr;
    StatsView *m_stats = nullptr;
    FilterPanel *m_filters = nullptr;
    CalendarWidget *m_calendar = nullptr;
    DayPanel *m_dayPanel = nullptr;
    TrackerWidget *m_tracker = nullptr;
    QVBoxLayout *m_todayList = nullptr;
    QVBoxLayout *m_weekList = nullptr;
    QVBoxLayout *m_recommendationList = nullptr;
    QVBoxLayout *m_favoritesList = nullptr;
    QLabel *m_databasePath = nullptr;
    QList<QPushButton *> m_navButtons;
    QDate m_selectedDate = QDate::currentDate();

    QWidget *buildSidebar();
    QWidget *buildHomePage();
    QWidget *buildTrackerPage();
    QWidget *buildFavoritesPage();
    QWidget *buildSettingsPage();
    QWidget *buildListSection(const QString &title, QVBoxLayout **target);
    QWidget *buildNotificationsSection();

    QPushButton *navButton(const QString &text, int page);
    void populateCompactList(QVBoxLayout *layout, const QList<Scholarship> &scholarships, const QString &emptyText, bool recommendations = false);
    void populateFavorites();
    void exportData(const QString &kind);
    void switchPage(int index);
    QString greetingText() const;
};
