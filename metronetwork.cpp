#include "metronetwork.h"
#include <QQueue>

MetroNetwork::MetroNetwork() {}

void MetroNetwork::addStation(const Station& station) {
    m_stations[station.id] = station;
    m_nameToId[station.name] = station.id;
}

void MetroNetwork::addLine(const MetroLine& line) {
    m_lines[line.id] = line;
    for (int sid : line.stationIds) {
        if (m_stations.contains(sid)) {
            m_stations[sid].lineIds.insert(line.id);
        }
    }
}

void MetroNetwork::buildGraph() {
    m_adjacency.clear();
    for (auto it = m_lines.constBegin(); it != m_lines.constEnd(); ++it) {
        const auto& ids = it.value().stationIds;
        int lineId = it.key();
        for (int i = 0; i < ids.size() - 1; i++) {
            int a = ids[i], b = ids[i + 1];
            m_adjacency[a].append({b, lineId});
            m_adjacency[b].append({a, lineId});
        }
    }
}

const Station* MetroNetwork::getStation(int id) const {
    auto it = m_stations.constFind(id);
    if (it != m_stations.constEnd()) return &it.value();
    return nullptr;
}

const Station* MetroNetwork::getStationByName(const QString& name) const {
    auto it = m_nameToId.constFind(name);
    if (it != m_nameToId.constEnd()) return getStation(it.value());
    return nullptr;
}

const MetroLine* MetroNetwork::getLine(int lineId) const {
    auto it = m_lines.constFind(lineId);
    if (it != m_lines.constEnd()) return &it.value();
    return nullptr;
}

QList<const Station*> MetroNetwork::getAllStations() const {
    QList<const Station*> list;
    for (auto it = m_stations.constBegin(); it != m_stations.constEnd(); ++it)
        list.append(&it.value());
    return list;
}

QList<const MetroLine*> MetroNetwork::getAllLines() const {
    QList<const MetroLine*> list;
    for (auto it = m_lines.constBegin(); it != m_lines.constEnd(); ++it)
        list.append(&it.value());
    return list;
}

QStringList MetroNetwork::getStationNameList() const {
    return m_nameToId.keys();
}

RouteResult MetroNetwork::findShortestPath(int startId, int endId) const {
    RouteResult result;
    if (startId == endId) {
        result.found = true;
        result.stationPath = {startId};
        result.totalStations = 0;
        result.transfers = 0;
        const Station* s = getStation(startId);
        result.summary = s ? QString("起点和终点相同: %1").arg(s->name) : "起点和终点相同";
        return result;
    }

    QHash<int, int> parent;
    QHash<int, int> usedLine;
    QQueue<int> queue;

    queue.enqueue(startId);
    parent[startId] = -1;
    usedLine[startId] = -1;

    while (!queue.isEmpty()) {
        int cur = queue.dequeue();
        auto it = m_adjacency.constFind(cur);
        if (it == m_adjacency.constEnd()) continue;

        for (const auto& [next, lineId] : it.value()) {
            if (parent.contains(next)) continue;
            parent[next] = cur;
            usedLine[next] = lineId;
            if (next == endId) {
                QList<int> path;
                QList<int> lines;
                int node = endId;
                while (node != -1) {
                    path.prepend(node);
                    if (usedLine[node] != -1)
                        lines.prepend(usedLine[node]);
                    node = parent[node];
                }
                result.found = true;
                result.stationPath = path;
                result.lineSegments = lines;
                result.totalStations = path.size() - 1;
                result.transfers = 0;
                for (int i = 1; i < lines.size(); i++) {
                    if (lines[i] != lines[i - 1]) result.transfers++;
                }

                QString text;
                text += QString("从 %1 出发\n").arg(getStation(path[0])->name);
                int segStart = 0;
                for (int i = 1; i < lines.size(); i++) {
                    if (lines[i] != lines[i - 1]) {
                        const MetroLine* ln = getLine(lines[i - 1]);
                        text += QString("→ 乘坐%1 (%2站) 至 %3\n")
                                    .arg(ln ? ln->name : "未知线路")
                                    .arg(i - segStart)
                                    .arg(getStation(path[i])->name);
                        text += QString("★ 在 %1 换乘%2\n")
                                    .arg(getStation(path[i])->name)
                                    .arg(getLine(lines[i]) ? getLine(lines[i])->name : "未知线路");
                        segStart = i;
                    }
                }
                const MetroLine* lastLine = getLine(lines.last());
                text += QString("→ 乘坐%1 (%2站) 至 %3\n")
                            .arg(lastLine ? lastLine->name : "未知线路")
                            .arg(lines.size() - segStart)
                            .arg(getStation(path.last())->name);
                text += QString("\n共 %1 站，换乘 %2 次").arg(result.totalStations).arg(result.transfers);
                result.summary = text;
                return result;
            }
            queue.enqueue(next);
        }
    }

    result.summary = "未找到可达路线";
    return result;
}

QList<int> MetroNetwork::getNeighborStations(int stationId) const {
    QList<int> neighbors;
    auto it = m_adjacency.constFind(stationId);
    if (it != m_adjacency.constEnd()) {
        for (const auto& [nid, _] : it.value())
            neighbors.append(nid);
    }
    return neighbors;
}

int MetroNetwork::getConnectingLine(int fromId, int toId) const {
    auto it = m_adjacency.constFind(fromId);
    if (it != m_adjacency.constEnd()) {
        for (const auto& [nid, lid] : it.value()) {
            if (nid == toId) return lid;
        }
    }
    return -1;
}
