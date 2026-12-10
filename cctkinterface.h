#pragma once

#include <QObject>
#include <QString>

class MainWindow;
class QRadioButton;
class QComboBox;

class CctkInterface : public QObject {
    Q_OBJECT
public:
    explicit CctkInterface(MainWindow *win, QObject *parent = nullptr);

public slots:
    void readValues();
    void setValues();

private:
    QString runRead(const QString &flag) const;
    bool runWrite(const QString &flagAndValue);
    QString cleanCmdForLog(const QString &rawCmd) const;

    MainWindow *m_win;

    const QString m_cmd = QStringLiteral("sudo /opt/dell/dcc/cctk ");

    QRadioButton *m_lastThermal = nullptr;
    QRadioButton *m_lastBattery = nullptr;
    int m_lastCustomStart = 0;
    int m_lastCustomStop  = 0;
    int m_lastKbdAc  = 0;
    int m_lastKbdBat = 0;
};