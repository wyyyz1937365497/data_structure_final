#ifndef METRONETWORK_H
#define METRONETWORK_H

#include <QHash>
#include <QList>
#include <QMap>
#include <QString>
#include "station.h"
#include "metroline.h"

struct RouteResult {
    bool found = false;
    QList<int> stationPath;
    QList<int> lineSegments;
    int totalStations = 0;
    int transfers = 0;
    QString summary;
};

class MetroNetwork {
public:
    MetroNetwork();

    void addStation(const Station& station);
    void addLine(const MetroLine& line);
    void buildGraph();

    const Station* getStation(int id) const;
    const Station* getStationByName(const QString& name) const;
    const MetroLine* getLine(int lineId) const;
    QList<const Station*> getAllStations() const;
    QList<const MetroLine*> getAllLines() const;
    QStringList getStationNameList() const;

    RouteResult findShortestPath(int startId, int endId) const;

    QList<int> getNeighborStations(int stationId) const;
    int getConnectingLine(int fromId, int toId) const;

    int stationCount() const { return m_stations.size(); }
    int lineCount() const { return m_lines.size(); }

private:
    QHash<int, Station> m_stations;
    QHash<int, MetroLine> m_lines;
    QMap<QString, int> m_nameToId;
    QHash<int, QList<QPair<int, int>>> m_adjacency;
};

#endif // METRONETWORK_H
