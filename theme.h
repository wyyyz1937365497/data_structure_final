#ifndef THEME_H
#define THEME_H

#include <QPalette>
#include <QApplication>
#include <QColor>

enum class ThemeMode {
    Auto,
    Light,
    Dark
};

class Theme {
public:
    static bool isDark() {
        if (s_mode == ThemeMode::Auto) {
            return detectSystemDark();
        }
        return s_mode == ThemeMode::Dark;
    }

    static void setMode(ThemeMode mode) {
        s_mode = mode;
        applyPalette();
    }

    static ThemeMode mode() { return s_mode; }

    static void applyPalette() {
        QPalette pal;
        if (isDark()) {
            pal.setColor(QPalette::Window, QColor(30, 30, 30));
            pal.setColor(QPalette::WindowText, QColor(220, 220, 220));
            pal.setColor(QPalette::Base, QColor(40, 40, 40));
            pal.setColor(QPalette::AlternateBase, QColor(50, 50, 50));
            pal.setColor(QPalette::Text, QColor(220, 220, 220));
            pal.setColor(QPalette::Button, QColor(50, 50, 50));
            pal.setColor(QPalette::ButtonText, QColor(220, 220, 220));
            pal.setColor(QPalette::BrightText, Qt::red);
            pal.setColor(QPalette::Highlight, QColor(42, 130, 218));
            pal.setColor(QPalette::HighlightedText, Qt::white);
            pal.setColor(QPalette::ToolTipBase, QColor(50, 50, 50));
            pal.setColor(QPalette::ToolTipText, QColor(220, 220, 220));
            pal.setColor(QPalette::PlaceholderText, QColor(120, 120, 120));
        }
        static_cast<QApplication*>(QApplication::instance())->setPalette(pal);
    }

    // Theme-aware colors for custom painting
    static QColor mapBackground() {
        return isDark() ? QColor(25, 25, 35) : QColor(248, 248, 252);
    }
    static QColor stationBorder() {
        return isDark() ? QColor(180, 180, 180) : Qt::black;
    }
    static QColor stationFill() {
        return isDark() ? QColor(50, 50, 60) : Qt::white;
    }
    static QColor labelText() {
        return isDark() ? QColor(200, 200, 210) : Qt::black;
    }
    static QColor legendBackground() {
        return isDark() ? QColor(40, 40, 48, 220) : QColor(255, 255, 255, 220);
    }
    static QColor legendBorder() {
        return isDark() ? QColor(80, 80, 90) : Qt::gray;
    }
    static QColor legendText() {
        return isDark() ? QColor(200, 200, 210) : Qt::black;
    }

private:
    static bool detectSystemDark() {
        QPalette sysPal = static_cast<QApplication*>(QApplication::instance())->palette();
        QColor windowColor = sysPal.color(QPalette::Window);
        return windowColor.lightness() < 128;
    }

    static ThemeMode s_mode;
};

#endif // THEME_H
