#ifndef METROLINE_H
#define METROLINE_H

#include <QString>
#include <QList>
#include <QColor>

struct MetroLine {
    int id = -1;
    QString name;
    QColor color;
    QList<int> stationIds;
};

#endif // METROLINE_H
