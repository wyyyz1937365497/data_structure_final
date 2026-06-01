#ifndef STATION_H
#define STATION_H

#include <QString>
#include <QSet>
#include <QPointF>

struct Station {
    int id = -1;
    QString name;
    QPointF mapPos;
    QSet<int> lineIds;

    bool isTransfer() const { return lineIds.size() > 1; }
};

#endif // STATION_H
