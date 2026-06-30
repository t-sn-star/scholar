#pragma once

#include <QObject>

class QApplication;

class ThemeService : public QObject
{
    Q_OBJECT

public:
    enum Theme {
        Light,
        Dark
    };

    explicit ThemeService(QObject *parent = nullptr);

    Theme currentTheme() const;
    void apply(QApplication &app, Theme theme);

private:
    Theme m_theme = Light;
};
