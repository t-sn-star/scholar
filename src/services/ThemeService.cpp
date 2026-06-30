#include "services/ThemeService.h"

#include <QApplication>
#include <QPalette>

ThemeService::ThemeService(QObject *parent)
    : QObject(parent)
{
}

ThemeService::Theme ThemeService::currentTheme() const
{
    return m_theme;
}

void ThemeService::apply(QApplication &app, Theme theme)
{
    m_theme = theme;
    QPalette palette;

    if (theme == Dark) {
        palette.setColor(QPalette::Window, QColor("#101114"));
        palette.setColor(QPalette::WindowText, QColor("#f7f7f8"));
        palette.setColor(QPalette::Base, QColor("#16181d"));
        palette.setColor(QPalette::AlternateBase, QColor("#1f232b"));
        palette.setColor(QPalette::Text, QColor("#f7f7f8"));
        palette.setColor(QPalette::Button, QColor("#1f232b"));
        palette.setColor(QPalette::ButtonText, QColor("#f7f7f8"));
        palette.setColor(QPalette::Highlight, QColor("#3b82f6"));
        palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
        app.setPalette(palette);
        app.setStyleSheet(R"(
            * { font-family: "Segoe UI", "Inter", "SF Pro Text"; font-size: 10.5pt; }
            QMainWindow, QWidget#AppRoot { background: #101114; color: #f7f7f8; }
            QWidget#Sidebar { background: #15171c; border-right: 1px solid #242832; }
            QPushButton { border: 1px solid #303642; border-radius: 8px; padding: 8px 12px; background: #1d2129; color: #f7f7f8; }
            QPushButton:hover { background: #242a35; }
            QPushButton:checked, QPushButton#PrimaryButton { background: #2563eb; border-color: #2563eb; color: white; }
            QLineEdit, QComboBox, QDateEdit, QListWidget, QTableWidget, QPlainTextEdit { background: #16191f; border: 1px solid #2a303b; border-radius: 8px; padding: 7px; color: #f7f7f8; }
            QFrame#Card, QFrame#StatCard, QFrame#Panel { background: #171a20; border: 1px solid #292f3a; border-radius: 10px; }
            QLabel#Title { font-size: 22pt; font-weight: 700; }
            QLabel#SectionTitle { font-size: 13pt; font-weight: 700; }
            QLabel#Muted { color: #9ca3af; }
            QCalendarWidget QWidget { alternate-background-color: #16191f; }
            QCalendarWidget QToolButton { border: 0; background: transparent; font-weight: 700; }
            QHeaderView::section { background: #1b1f27; border: 0; padding: 8px; color: #cbd5e1; }
            QScrollArea { border: 0; background: transparent; }
        )");
        return;
    }

    palette.setColor(QPalette::Window, QColor("#f6f7f9"));
    palette.setColor(QPalette::WindowText, QColor("#111827"));
    palette.setColor(QPalette::Base, QColor("#ffffff"));
    palette.setColor(QPalette::AlternateBase, QColor("#f1f5f9"));
    palette.setColor(QPalette::Text, QColor("#111827"));
    palette.setColor(QPalette::Button, QColor("#ffffff"));
    palette.setColor(QPalette::ButtonText, QColor("#111827"));
    palette.setColor(QPalette::Highlight, QColor("#2563eb"));
    palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
    app.setPalette(palette);
    app.setStyleSheet(R"(
        * { font-family: "Segoe UI", "Inter", "SF Pro Text"; font-size: 10.5pt; }
        QMainWindow, QWidget#AppRoot { background: #f6f7f9; color: #111827; }
        QWidget#Sidebar { background: rgba(255, 255, 255, 0.82); border-right: 1px solid #e5e7eb; }
        QPushButton { border: 1px solid #d9dee7; border-radius: 8px; padding: 8px 12px; background: #ffffff; color: #111827; }
        QPushButton:hover { background: #f1f5f9; }
        QPushButton:checked, QPushButton#PrimaryButton { background: #2563eb; border-color: #2563eb; color: white; }
        QLineEdit, QComboBox, QDateEdit, QListWidget, QTableWidget, QPlainTextEdit { background: #ffffff; border: 1px solid #dce1ea; border-radius: 8px; padding: 7px; color: #111827; }
        QFrame#Card, QFrame#StatCard, QFrame#Panel { background: #ffffff; border: 1px solid #e5e7eb; border-radius: 10px; }
        QLabel#Title { font-size: 22pt; font-weight: 700; }
        QLabel#SectionTitle { font-size: 13pt; font-weight: 700; }
        QLabel#Muted { color: #6b7280; }
        QCalendarWidget QWidget { alternate-background-color: #f8fafc; }
        QCalendarWidget QToolButton { border: 0; background: transparent; font-weight: 700; }
        QHeaderView::section { background: #f8fafc; border: 0; padding: 8px; color: #475569; }
        QScrollArea { border: 0; background: transparent; }
    )");
}
