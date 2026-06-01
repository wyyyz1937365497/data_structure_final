#ifndef METROMAPWIDGET_H
#define METROMAPWIDGET_H

#include <QWidget>
#include "metronetwork.h"

class MetroMapWidget : public QWidget {
    Q_OBJECT

public:
    explicit MetroMapWidget(MetroNetwork* network, QWidget* parent = nullptr);
    QSize sizeHint() const override { return QSize(1200, 1000); }
    QSize minimumSizeHint() const override { return QSize(800, 600); }

public slots:
    void highlightRoute(const RouteResult& route);
    void clearHighlight();

signals:
    void stationClicked(int stationId);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void drawLines(QPainter& painter);
    void drawStations(QPainter& painter);
    void drawHighlightedRoute(QPainter& painter);
    void drawLegend(QPainter& painter);
    int findStationAt(const QPointF& pos) const;
    QPointF mapToWidget(const QPointF& mapPos) const;
    QPointF widgetToMap(const QPointF& widgetPos) const;
    void fitToView();

    MetroNetwork* m_network;
    RouteResult m_currentRoute;
    bool m_hasRoute = false;

    double m_zoomFactor = 1.0;
    QPointF m_panOffset;
    bool m_isDragging = false;
    QPoint m_lastDragPos;

    static constexpr int STATION_RADIUS = 5;
    static constexpr int TRANSFER_RADIUS = 7;
    static constexpr int HIT_TOLERANCE = 15;
};

#endif // METROMAPWIDGET_H
