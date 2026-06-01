#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "metronetwork.h"
#include "metromapwidget.h"
#include "routepanel.h"
#include "theme.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onAddLine();
    void onAbout();
    void onToggleTheme();

private:
    void applyThemeStyles();

    Ui::MainWindow *ui;
    MetroNetwork* m_network;
    MetroMapWidget* m_mapWidget;
    RoutePanel* m_routePanel;
    QAction* m_themeAction;
};
#endif // MAINWINDOW_H
