#include "metromapwidget.h"
#include "theme.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QWheelEvent>
#include <algorithm>

MetroMapWidget::MetroMapWidget(MetroNetwork* network, QWidget* parent)
    : QWidget(parent), m_network(network) {
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
}

void MetroMapWidget::fitToView() {
    if (!m_network || m_network->stationCount() == 0) return;

    double minX = 1e9, minY = 1e9, maxX = -1e9, maxY = -1e9;
    for (const Station* s : m_network->getAllStations()) {
        minX = std::min(minX, s->mapPos.x());
        minY = std::min(minY, s->mapPos.y());
        maxX = std::max(maxX, s->mapPos.x());
        maxY = std::max(maxY, s->mapPos.y());
    }

    double dataW = maxX - minX;
    double dataH = maxY - minY;
    if (dataW <= 0 || dataH <= 0) return;

    double margin = 50;
    double viewW = width() - 2 * margin;
    double viewH = height() - 2 * margin;
    if (viewW <= 0 || viewH <= 0) return;

    m_zoomFactor = std::min(viewW / dataW, viewH / dataH);
    m_panOffset = QPointF(
        margin + (viewW - dataW * m_zoomFactor) / 2 - minX * m_zoomFactor,
        margin + (viewH - dataH * m_zoomFactor) / 2 - minY * m_zoomFactor
    );
    update();
}

QPointF MetroMapWidget::mapToWidget(const QPointF& mapPos) const {
    return QPointF(mapPos.x() * m_zoomFactor + m_panOffset.x(),
                   mapPos.y() * m_zoomFactor + m_panOffset.y());
}

QPointF MetroMapWidget::widgetToMap(const QPointF& widgetPos) const {
    return QPointF((widgetPos.x() - m_panOffset.x()) / m_zoomFactor,
                   (widgetPos.y() - m_panOffset.y()) / m_zoomFactor);
}

void MetroMapWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), Theme::mapBackground());

    painter.save();
    drawLines(painter);
    if (m_hasRoute) drawHighlightedRoute(painter);
    drawStations(painter);
    painter.restore();

    drawLegend(painter);
}

void MetroMapWidget::drawLines(QPainter& painter) {
    for (const MetroLine* line : m_network->getAllLines()) {
        if (line->stationIds.size() < 2) continue;

        QPen pen(line->color, 3.5);
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        painter.setPen(pen);

        QPainterPath path;
        const Station* first = m_network->getStation(line->stationIds[0]);
        path.moveTo(mapToWidget(first->mapPos));
        for (int i = 1; i < line->stationIds.size(); i++) {
            const Station* s = m_network->getStation(line->stationIds[i]);
            path.lineTo(mapToWidget(s->mapPos));
        }
        painter.drawPath(path);
    }
}

void MetroMapWidget::drawStations(QPainter& painter) {
    bool showAllLabels = m_zoomFactor > 0.9;

    for (const Station* s : m_network->getAllStations()) {
        QPointF wp = mapToWidget(s->mapPos);
        bool transfer = s->isTransfer();
        int r = transfer ? TRANSFER_RADIUS : STATION_RADIUS;

        painter.setPen(QPen(Theme::stationBorder(), transfer ? 2.5 : 1.8));
        painter.setBrush(Theme::stationFill());
        painter.drawEllipse(wp, r, r);

        if (transfer || showAllLabels) {
            QFont labelFont("Microsoft YaHei", transfer ? 9 : 7);
            painter.setFont(labelFont);
            painter.setPen(Theme::labelText());
            QPointF textPos = wp + QPointF(r + 3, 5);
            painter.drawText(textPos, s->name);
        }
    }
}

void MetroMapWidget::drawHighlightedRoute(QPainter& painter) {
    const auto& path = m_currentRoute.stationPath;
    if (path.size() < 2) return;

    bool dark = Theme::isDark();
    QColor routeColor = dark ? QColor(80, 160, 255, 180) : QColor(0, 100, 255, 180);

    QPen routePen(routeColor, 7.0);
    routePen.setCapStyle(Qt::RoundCap);
    routePen.setJoinStyle(Qt::RoundJoin);
    painter.setPen(routePen);

    QPainterPath pp;
    const Station* first = m_network->getStation(path[0]);
    pp.moveTo(mapToWidget(first->mapPos));
    for (int i = 1; i < path.size(); i++) {
        const Station* s = m_network->getStation(path[i]);
        pp.lineTo(mapToWidget(s->mapPos));
    }
    painter.drawPath(pp);

    // Start station (green)
    painter.setPen(QPen(Qt::darkGreen, 2.5));
    painter.setBrush(QColor(0, 200, 0));
    painter.drawEllipse(mapToWidget(first->mapPos), 10, 10);
    painter.setPen(Qt::white);
    painter.setFont(QFont("Microsoft YaHei", 7, QFont::Bold));
    QRectF startRect(mapToWidget(first->mapPos).x() - 10,
                     mapToWidget(first->mapPos).y() - 8, 20, 16);
    painter.drawText(startRect, Qt::AlignCenter, "起");

    // End station (red)
    const Station* last = m_network->getStation(path.last());
    QPointF endPt = mapToWidget(last->mapPos);
    painter.setPen(QPen(Qt::darkRed, 2.5));
    painter.setBrush(QColor(220, 50, 50));
    painter.drawEllipse(endPt, 10, 10);
    painter.setPen(Qt::white);
    QRectF endRect(endPt.x() - 10, endPt.y() - 8, 20, 16);
    painter.drawText(endRect, Qt::AlignCenter, "终");

    // Transfer stations along route
    const auto& lines = m_currentRoute.lineSegments;
    for (int i = 1; i < lines.size(); i++) {
        if (lines[i] != lines[i - 1]) {
            const Station* ts = m_network->getStation(path[i]);
            QPointF tp = mapToWidget(ts->mapPos);
            painter.setPen(QPen(QColor(255, 140, 0), 2.5));
            painter.setBrush(QColor(255, 200, 50));
            painter.drawEllipse(tp, 9, 9);
            painter.setPen(dark ? Qt::white : Qt::black);
            painter.setFont(QFont("Microsoft YaHei", 6));
            QRectF tRect(tp.x() - 8, tp.y() - 7, 16, 14);
            painter.drawText(tRect, Qt::AlignCenter, "换");
        }
    }
}

void MetroMapWidget::drawLegend(QPainter& painter) {
    int legendW = 140;
    int lineH = 20;
    auto allLines = m_network->getAllLines();
    int legendH = allLines.size() * lineH + 24;

    int x = width() - legendW - 10;
    int y = 10;

    painter.fillRect(x, y, legendW, legendH, Theme::legendBackground());
    painter.setPen(QPen(Theme::legendBorder(), 1));
    painter.drawRect(x, y, legendW, legendH);

    painter.setPen(Theme::legendText());
    painter.setFont(QFont("Microsoft YaHei", 8, QFont::Bold));
    painter.drawText(x + 5, y + 15, "线路图例");

    painter.setFont(QFont("Microsoft YaHei", 7));
    int cy = y + 26;
    for (const MetroLine* line : allLines) {
        painter.setPen(QPen(line->color, 3));
        painter.drawLine(x + 8, cy, x + 38, cy);
        painter.setPen(Theme::legendText());
        painter.drawText(x + 42, cy + 4, line->name);
        cy += lineH;
    }
}

void MetroMapWidget::highlightRoute(const RouteResult& route) {
    m_currentRoute = route;
    m_hasRoute = route.found;
    update();
}

void MetroMapWidget::clearHighlight() {
    m_hasRoute = false;
    update();
}

void MetroMapWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        int sid = findStationAt(event->position());
        if (sid >= 0) {
            emit stationClicked(sid);
            return;
        }
        m_isDragging = true;
        m_lastDragPos = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
}

void MetroMapWidget::mouseMoveEvent(QMouseEvent* event) {
    if (m_isDragging) {
        QPoint delta = event->pos() - m_lastDragPos;
        m_panOffset += QPointF(delta);
        m_lastDragPos = event->pos();
        update();
    }
}

void MetroMapWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_isDragging = false;
        setCursor(Qt::ArrowCursor);
    }
}

void MetroMapWidget::wheelEvent(QWheelEvent* event) {
    double factor = event->angleDelta().y() > 0 ? 1.15 : 1.0 / 1.15;
    double newZoom = m_zoomFactor * factor;
    if (newZoom < 0.2 || newZoom > 5.0) return;

    QPointF mousePos = event->position();
    m_panOffset = mousePos - factor * (mousePos - m_panOffset);
    m_zoomFactor = newZoom;
    update();
}

void MetroMapWidget::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    if (m_zoomFactor == 1.0 && m_panOffset.isNull()) {
        fitToView();
    }
}

int MetroMapWidget::findStationAt(const QPointF& pos) const {
    QPointF mapPos = widgetToMap(pos);
    double bestDist = HIT_TOLERANCE / m_zoomFactor;
    int bestId = -1;

    for (const Station* s : m_network->getAllStations()) {
        double dx = s->mapPos.x() - mapPos.x();
        double dy = s->mapPos.y() - mapPos.y();
        double dist = std::sqrt(dx * dx + dy * dy);
        if (dist < bestDist) {
            bestDist = dist;
            bestId = s->id;
        }
    }
    return bestId;
}
