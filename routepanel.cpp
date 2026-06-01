#include "routepanel.h"
#include "theme.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

RoutePanel::RoutePanel(MetroNetwork* network, QWidget* parent)
    : QWidget(parent), m_network(network) {
    setupUI();
    populateStationList();
}

void RoutePanel::setupUI() {
    setFixedWidth(320);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(8);

    auto* titleLabel = new QLabel("上海地铁换乘指南");
    titleLabel->setFont(QFont("Microsoft YaHei", 14, QFont::Bold));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("color: #333; padding: 5px;");
    mainLayout->addWidget(titleLabel);

    auto* sep = new QFrame();
    sep->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(sep);

    // Start station
    mainLayout->addWidget(new QLabel("起点站:"));
    m_startCombo = new QComboBox();
    m_startCombo->setEditable(true);
    m_startCombo->setPlaceholderText("输入或选择起点站...");
    mainLayout->addWidget(m_startCombo);

    // End station
    mainLayout->addWidget(new QLabel("终点站:"));
    m_endCombo = new QComboBox();
    m_endCombo->setEditable(true);
    m_endCombo->setPlaceholderText("输入或选择终点站...");
    mainLayout->addWidget(m_endCombo);

    // Buttons row 1
    auto* btnLayout1 = new QHBoxLayout();
    m_swapButton = new QPushButton("交换起终点");
    m_findButton = new QPushButton("查询路线");
    m_findButton->setStyleSheet(
        "QPushButton { background-color: #0078D4; color: white; "
        "font-weight: bold; padding: 8px; border-radius: 4px; }"
        "QPushButton:hover { background-color: #106EBE; }");
    btnLayout1->addWidget(m_swapButton);
    btnLayout1->addWidget(m_findButton);
    mainLayout->addLayout(btnLayout1);

    // Clear button
    m_clearButton = new QPushButton("清除路线");
    m_clearButton->setStyleSheet("padding: 6px;");
    mainLayout->addWidget(m_clearButton);

    // Separator
    auto* sep2 = new QFrame();
    sep2->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(sep2);

    // Result
    mainLayout->addWidget(new QLabel("换乘指南:"));
    m_resultDisplay = new QTextEdit();
    m_resultDisplay->setReadOnly(true);
    m_resultDisplay->setFont(QFont("Microsoft YaHei", 10));
    m_resultDisplay->setPlaceholderText("选择起点和终点后点击查询...");
    m_resultDisplay->setStyleSheet(
        "QTextEdit { background-color: #F5F5F5; border: 1px solid #DDD; "
        "border-radius: 4px; padding: 8px; }");
    mainLayout->addWidget(m_resultDisplay);

    // Hint label
    m_hintLabel = new QLabel("提示: 点击地图选择起点站");
    m_hintLabel->setStyleSheet("color: #888; font-size: 11px; padding: 4px;");
    m_hintLabel->setWordWrap(true);
    mainLayout->addWidget(m_hintLabel);

    // Connections
    connect(m_findButton, &QPushButton::clicked, this, &RoutePanel::onFindRoute);
    connect(m_swapButton, &QPushButton::clicked, this, &RoutePanel::onSwapStations);
    connect(m_clearButton, &QPushButton::clicked, this, &RoutePanel::onClearRoute);
}

void RoutePanel::populateStationList() {
    QStringList names = m_network->getStationNameList();
    names.sort();
    m_startCombo->addItems(names);
    m_endCombo->addItems(names);
}

void RoutePanel::onStationClicked(int stationId) {
    const Station* s = m_network->getStation(stationId);
    if (!s) return;

    if (m_clickMode == 0) {
        setStartStation(stationId);
        m_hintLabel->setText(QString("已设起点: %1，请点击地图选择终点站").arg(s->name));
        m_clickMode = 1;
    } else {
        setEndStation(stationId);
        m_hintLabel->setText(QString("已设终点: %1，点击查询或重新选择").arg(s->name));
        m_clickMode = 0;
    }
}

void RoutePanel::setStartStation(int stationId) {
    const Station* s = m_network->getStation(stationId);
    if (!s) return;
    int idx = m_startCombo->findText(s->name);
    if (idx >= 0) m_startCombo->setCurrentIndex(idx);
    else m_startCombo->setCurrentText(s->name);
}

void RoutePanel::setEndStation(int stationId) {
    const Station* s = m_network->getStation(stationId);
    if (!s) return;
    int idx = m_endCombo->findText(s->name);
    if (idx >= 0) m_endCombo->setCurrentIndex(idx);
    else m_endCombo->setCurrentText(s->name);
}

void RoutePanel::onFindRoute() {
    QString startName = m_startCombo->currentText().trimmed();
    QString endName = m_endCombo->currentText().trimmed();

    if (startName.isEmpty() || endName.isEmpty()) {
        m_resultDisplay->setHtml("<p style='color:red;'>请选择起点站和终点站</p>");
        return;
    }

    const Station* startS = m_network->getStationByName(startName);
    const Station* endS = m_network->getStationByName(endName);

    if (!startS) {
        m_resultDisplay->setHtml(QString("<p style='color:red;'>未找到站点: %1</p>").arg(startName));
        return;
    }
    if (!endS) {
        m_resultDisplay->setHtml(QString("<p style='color:red;'>未找到站点: %1</p>").arg(endName));
        return;
    }

    RouteResult result = m_network->findShortestPath(startS->id, endS->id);
    displayResult(result);
    emit routeFound(result);
}

void RoutePanel::onSwapStations() {
    QString tmp = m_startCombo->currentText();
    m_startCombo->setCurrentText(m_endCombo->currentText());
    m_endCombo->setCurrentText(tmp);
}

void RoutePanel::onClearRoute() {
    m_startCombo->setCurrentIndex(-1);
    m_endCombo->setCurrentIndex(-1);
    m_resultDisplay->clear();
    m_hintLabel->setText("提示: 点击地图选择起点站");
    m_clickMode = 0;

    RouteResult empty;
    empty.found = false;
    emit routeFound(empty);
}

void RoutePanel::displayResult(const RouteResult& result) {
    if (!result.found) {
        m_resultDisplay->setHtml(
            QString("<p style='color:red; font-weight:bold;'>未找到路线</p>"
                    "<p>%1</p>").arg(result.summary));
        return;
    }

    if (result.stationPath.size() <= 1) {
        const Station* s = m_network->getStation(result.stationPath[0]);
        m_resultDisplay->setHtml(
            QString("<p style='color:blue;'>起点和终点相同: %1</p>").arg(s ? s->name : ""));
        return;
    }

    QString html;
    html += "<div style='font-family: Microsoft YaHei;'>";

    const Station* startS = m_network->getStation(result.stationPath[0]);
    html += QString("<p style='font-size:13pt; color:#0078D4;'><b>起点: %1</b></p>")
                .arg(startS->name);

    const auto& path = result.stationPath;
    const auto& lines = result.lineSegments;

    // Group by line segments
    int segStart = 0;
    for (int i = 1; i < lines.size(); i++) {
        if (lines[i] != lines[i - 1]) {
            const MetroLine* ln = m_network->getLine(lines[i - 1]);
            const Station* to = m_network->getStation(path[i]);
            html += QString("<p style='margin-left:10px;'>"
                            "<span style='color:%1;'>━━</span> "
                            "乘坐 <b>%2</b> (%3站) → <b>%4</b></p>")
                        .arg(ln ? ln->color.name() : "#999")
                        .arg(ln ? ln->name : "未知线路")
                        .arg(i - segStart)
                        .arg(to->name);
            html += QString("<p style='margin-left:20px; color:#FF8C00;'>"
                            "★ 在 <b>%1</b> 换乘 <b>%2</b></p>")
                        .arg(to->name)
                        .arg(m_network->getLine(lines[i]) ? m_network->getLine(lines[i])->name : "未知线路");
            segStart = i;
        }
    }
    // Last segment
    const MetroLine* lastLine = m_network->getLine(lines.last());
    const Station* endS = m_network->getStation(path.last());
    html += QString("<p style='margin-left:10px;'>"
                    "<span style='color:%1;'>━━</span> "
                    "乘坐 <b>%2</b> (%3站) → <b>%4</b></p>")
                .arg(lastLine ? lastLine->color.name() : "#999")
                .arg(lastLine ? lastLine->name : "未知线路")
                .arg(lines.size() - segStart)
                .arg(endS->name);

    html += QString("<p style='font-size:13pt; color:#D4380D;'><b>终点: %1</b></p>")
                .arg(endS->name);

    html += "<hr style='border:1px solid #DDD;'>";
    html += QString("<p><b>共 %1 站，换乘 %2 次</b></p>")
                .arg(result.totalStations).arg(result.transfers);
    html += "</div>";

    m_resultDisplay->setHtml(html);
}

void RoutePanel::updateTheme() {
    bool dark = Theme::isDark();

    if (dark) {
        setStyleSheet(
            "QWidget { background-color: #1e1e1e; color: #ddd; }"
            "QComboBox { background-color: #2d2d2d; color: #ddd; border: 1px solid #555; "
            "border-radius: 4px; padding: 5px; }"
            "QComboBox QAbstractItemView { background-color: #2d2d2d; color: #ddd; "
            "selection-background-color: #3d3d3d; }"
            "QComboBox::drop-down { border: none; }"
            "QPushButton { background-color: #3d3d3d; color: #ddd; border: 1px solid #555; "
            "border-radius: 4px; padding: 6px; }"
            "QPushButton:hover { background-color: #4d4d4d; }"
            "QTextEdit { background-color: #252525; color: #ddd; border: 1px solid #444; "
            "border-radius: 4px; padding: 8px; }"
            "QLabel { color: #ccc; }"
            "QFrame { color: #555; }");
        m_findButton->setStyleSheet(
            "QPushButton { background-color: #0078D4; color: white; "
            "font-weight: bold; padding: 8px; border-radius: 4px; }"
            "QPushButton:hover { background-color: #106EBE; }");
        m_hintLabel->setStyleSheet("color: #888; font-size: 11px; padding: 4px;");
    } else {
        setStyleSheet("");
        m_findButton->setStyleSheet(
            "QPushButton { background-color: #0078D4; color: white; "
            "font-weight: bold; padding: 8px; border-radius: 4px; }"
            "QPushButton:hover { background-color: #106EBE; }");
        m_resultDisplay->setStyleSheet(
            "QTextEdit { background-color: #F5F5F5; border: 1px solid #DDD; "
            "border-radius: 4px; padding: 8px; }");
        m_hintLabel->setStyleSheet("color: #888; font-size: 11px; padding: 4px;");
    }
    update();
}
