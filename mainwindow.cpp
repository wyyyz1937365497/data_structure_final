#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "shanghaidata.h"
#include "addlinedialog.h"
#include "theme.h"
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMessageBox>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_network(new MetroNetwork())
{
    ui->setupUi(this);
    setWindowTitle("上海地铁换乘指南系统");
    resize(1400, 900);

    Theme::applyPalette();

    ShanghaiData::loadAllData(*m_network);

    m_mapWidget = new MetroMapWidget(m_network, this);
    m_routePanel = new RoutePanel(m_network, this);

    QWidget* central = new QWidget(this);
    auto* mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(5, 5, 5, 5);

    auto* scrollArea = new QScrollArea();
    scrollArea->setWidget(m_mapWidget);
    scrollArea->setWidgetResizable(true);
    scrollArea->setMinimumWidth(700);

    mainLayout->addWidget(scrollArea, 3);
    mainLayout->addWidget(m_routePanel, 0);
    setCentralWidget(central);

    connect(m_routePanel, &RoutePanel::routeFound,
            m_mapWidget, &MetroMapWidget::highlightRoute);
    connect(m_mapWidget, &MetroMapWidget::stationClicked,
            m_routePanel, &RoutePanel::onStationClicked);

    // Menu
    auto* fileMenu = menuBar()->addMenu("文件");
    fileMenu->addAction("退出", this, &QWidget::close);

    auto* toolMenu = menuBar()->addMenu("工具");
    toolMenu->addAction("添加线路", this, &MainWindow::onAddLine);

    auto* viewMenu = menuBar()->addMenu("视图");
    m_themeAction = viewMenu->addAction("切换深色/浅色模式", this, &MainWindow::onToggleTheme);
    viewMenu->addAction("跟随系统", [this]() {
        Theme::setMode(ThemeMode::Auto);
        applyThemeStyles();
    });

    auto* helpMenu = menuBar()->addMenu("帮助");
    helpMenu->addAction("关于", this, &MainWindow::onAbout);

    applyThemeStyles();
    statusBar()->showMessage("点击地图选择站点，或使用右侧面板查询路线");
}

MainWindow::~MainWindow()
{
    delete ui;
    delete m_network;
}

void MainWindow::onToggleTheme() {
    if (Theme::isDark()) {
        Theme::setMode(ThemeMode::Light);
    } else {
        Theme::setMode(ThemeMode::Dark);
    }
    applyThemeStyles();
}

void MainWindow::applyThemeStyles() {
    Theme::applyPalette();
    bool dark = Theme::isDark();

    m_mapWidget->update();

    if (dark) {
        m_themeAction->setText("切换到浅色模式");
        menuBar()->setStyleSheet(
            "QMenuBar { background-color: #2b2b2b; color: #ddd; }"
            "QMenuBar::item:selected { background-color: #3d3d3d; }"
            "QMenu { background-color: #2b2b2b; color: #ddd; border: 1px solid #555; }"
            "QMenu::item:selected { background-color: #3d3d3d; }");
        statusBar()->setStyleSheet(
            "QStatusBar { background-color: #2b2b2b; color: #aaa; }");
    } else {
        m_themeAction->setText("切换到深色模式");
        menuBar()->setStyleSheet("");
        statusBar()->setStyleSheet("");
    }

    m_routePanel->updateTheme();
}

void MainWindow::onAddLine() {
    AddLineDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    QString name = dlg.lineName();
    QColor color = dlg.lineColor();
    QStringList stations = dlg.stationNames();

    if (name.isEmpty() || stations.size() < 2) {
        QMessageBox::warning(this, "错误", "线路名称不能为空，且至少需要2个站点");
        return;
    }

    int lineId = m_network->lineCount() + 1;
    MetroLine line;
    line.id = lineId;
    line.name = name;
    line.color = color;

    double baseX = 150 + (lineId % 8) * 180;
    double baseY = 150 + (lineId / 8) * 270;
    double step = 54;

    for (int i = 0; i < stations.size(); i++) {
        const Station* existing = m_network->getStationByName(stations[i]);
        if (existing) {
            line.stationIds.append(existing->id);
        } else {
            int sid = m_network->stationCount();
            Station s;
            s.id = sid;
            s.name = stations[i];
            s.mapPos = QPointF(baseX + i * step, baseY);
            m_network->addStation(s);
            line.stationIds.append(sid);
        }
    }

    m_network->addLine(line);
    m_network->buildGraph();

    m_mapWidget->update();
    m_routePanel->populateStationList();
    statusBar()->showMessage(QString("已添加线路: %1 (%2个站点)").arg(name).arg(stations.size()));
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "关于",
        "上海地铁换乘指南系统\n\n"
        "数据结构课程大作业\n"
        "功能：\n"
        "• 图形化显示地铁网络\n"
        "• 动态添加线路和站点\n"
        "• BFS最短路径换乘查询\n"
        "• 图形化显示乘车路径\n"
        "• 深色/浅色模式切换");
}
