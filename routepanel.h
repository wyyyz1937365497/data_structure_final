#ifndef ROUTEPANEL_H
#define ROUTEPANEL_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include "metronetwork.h"

class RoutePanel : public QWidget {
    Q_OBJECT

public:
    explicit RoutePanel(MetroNetwork* network, QWidget* parent = nullptr);

    void setStartStation(int stationId);
    void setEndStation(int stationId);
    void populateStationList();
    void updateTheme();

public slots:
    void onStationClicked(int stationId);
    void onFindRoute();
    void onSwapStations();
    void onClearRoute();

signals:
    void routeFound(const RouteResult& route);

private:
    void setupUI();
    void displayResult(const RouteResult& result);

    MetroNetwork* m_network;

    QComboBox* m_startCombo;
    QComboBox* m_endCombo;
    QPushButton* m_findButton;
    QPushButton* m_swapButton;
    QPushButton* m_clearButton;
    QTextEdit* m_resultDisplay;
    QLabel* m_hintLabel;

    int m_clickMode = 0;
};

#endif // ROUTEPANEL_H
