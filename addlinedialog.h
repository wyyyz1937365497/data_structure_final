#ifndef ADDLINEDIALOG_H
#define ADDLINEDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QColorDialog>

class AddLineDialog : public QDialog {
    Q_OBJECT

public:
    explicit AddLineDialog(QWidget* parent = nullptr);

    QString lineName() const;
    QColor lineColor() const;
    QStringList stationNames() const;

private slots:
    void onChooseColor();

private:
    QLineEdit* m_nameEdit;
    QTextEdit* m_stationsEdit;
    QPushButton* m_colorButton;
    QColor m_color;
};

#endif // ADDLINEDIALOG_H
