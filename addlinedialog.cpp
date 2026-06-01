#include "addlinedialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>

AddLineDialog::AddLineDialog(QWidget* parent)
    : QDialog(parent), m_color(Qt::black) {
    setWindowTitle("添加地铁线路");
    setMinimumWidth(400);

    auto* layout = new QVBoxLayout(this);

    auto* formLayout = new QFormLayout();
    m_nameEdit = new QLineEdit();
    m_nameEdit->setPlaceholderText("例如: 19号线");
    formLayout->addRow("线路名称:", m_nameEdit);

    m_colorButton = new QPushButton("选择颜色");
    m_colorButton->setStyleSheet("background-color: black; color: white; padding: 5px;");
    connect(m_colorButton, &QPushButton::clicked, this, &AddLineDialog::onChooseColor);
    formLayout->addRow("线路颜色:", m_colorButton);

    layout->addLayout(formLayout);

    layout->addWidget(new QLabel("站点列表 (每行一个站名):"));
    m_stationsEdit = new QTextEdit();
    m_stationsEdit->setPlaceholderText(
        "人民广场\n"
        "南京西路\n"
        "静安寺\n"
        "...");
    m_stationsEdit->setMaximumHeight(200);
    layout->addWidget(m_stationsEdit);

    auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttonBox);
}

void AddLineDialog::onChooseColor() {
    QColor c = QColorDialog::getColor(m_color, this, "选择线路颜色");
    if (c.isValid()) {
        m_color = c;
        m_colorButton->setStyleSheet(
            QString("background-color: %1; color: white; padding: 5px;")
                .arg(c.name()));
    }
}

QString AddLineDialog::lineName() const {
    return m_nameEdit->text().trimmed();
}

QColor AddLineDialog::lineColor() const {
    return m_color;
}

QStringList AddLineDialog::stationNames() const {
    QStringList names;
    for (const QString& line : m_stationsEdit->toPlainText().split('\n')) {
        QString trimmed = line.trimmed();
        if (!trimmed.isEmpty()) names.append(trimmed);
    }
    return names;
}
