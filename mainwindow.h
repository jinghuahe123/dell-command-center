#pragma once

#include <QMainWindow>
#include <QList>
#include <QWidget>
#include <QLabel>
#include <initializer_list>
#include <functional>

class QLabel;
class QRadioButton;
class QComboBox;
class QLineEdit;
class QPushButton;
class QPlainTextEdit;
class QListWidget;
class QStackedWidget;
class CctkInterface;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

    // accessors used by CctkInterface
    QRadioButton *radioOptimized()  { return m_radioOptimized; }
    QRadioButton *radioCool()       { return m_radioCool; }
    QRadioButton *radioQuiet()      { return m_radioQuiet; }
    QRadioButton *radioUltra()      { return m_radioUltra; }

    QRadioButton *radioAdaptive()   { return m_radioAdaptive; }
    QRadioButton *radioStandard()   { return m_radioStandard; }
    QRadioButton *radioPrimAc()     { return m_radioPrimAc; }
    QRadioButton *expressCharge()   { return m_expressCharge; }
    QRadioButton *radioCustom()     { return m_radioCustom; }

    QLineEdit *entryStart()         { return m_entryStart; }
    QLineEdit *entryStop()          { return m_entryStop; }

    QComboBox *dropdownKbdAc()      { return m_dropdownKbdAc; }
    QComboBox *dropdownKbdBat()     { return m_dropdownKbdBat; }

    QWidget *lblThermManag()        { return m_lblThermManag; }
    QWidget *lblBattChargeConf()    { return m_lblBattChargeConf; }
    QWidget *lblKbd()               { return m_lblKbd; }
    QWidget *lblKbdAc()             { return m_lblKbdAc; }
    QWidget *lblKbdBat()            { return m_lblKbdBat; }
    QWidget *boxEntryThresholds()   { return m_boxEntryThresholds; }

    void setSensitive(bool on, std::initializer_list<QWidget*> widgets);
    void sendMsg(int workStatus, const QString &msg);
    void appendLog(const QString &text);

private:
    void buildUi();
    void startThread(std::function<void()> fn);

    QLabel       *m_lblStatus = nullptr;
    QLabel       *m_spinnerLabel = nullptr;

    QWidget      *m_lblThermManag = nullptr;
    QRadioButton *m_radioOptimized = nullptr;
    QRadioButton *m_radioCool = nullptr;
    QRadioButton *m_radioQuiet = nullptr;
    QRadioButton *m_radioUltra = nullptr;

    QWidget      *m_lblBattChargeConf = nullptr;
    QRadioButton *m_radioAdaptive = nullptr;
    QRadioButton *m_radioStandard = nullptr;
    QRadioButton *m_radioPrimAc = nullptr;
    QRadioButton *m_expressCharge = nullptr;
    QRadioButton *m_radioCustom = nullptr;

    QWidget      *m_boxEntryThresholds = nullptr;
    QLineEdit    *m_entryStart = nullptr;
    QLineEdit    *m_entryStop = nullptr;

    QWidget      *m_lblKbd = nullptr;
    QLabel       *m_lblKbdAc = nullptr;
    QLabel       *m_lblKbdBat = nullptr;
    QComboBox    *m_dropdownKbdAc = nullptr;
    QComboBox    *m_dropdownKbdBat = nullptr;

    QPushButton  *m_discardButton = nullptr;
    QPushButton  *m_applyButton = nullptr;

    QPlainTextEdit *m_logBox = nullptr;
    QListWidget    *m_sidebar = nullptr;
    QStackedWidget *m_contentStack = nullptr;

    CctkInterface *m_cctk = nullptr;
};