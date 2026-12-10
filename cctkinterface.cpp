#include "cctkinterface.h"
#include "mainwindow.h"

#include <QProcess>
#include <QRadioButton>
#include <QComboBox>
#include <QLineEdit>
#include <QRegularExpression>
#include <QLabel>
#include <stdexcept>

CctkInterface::CctkInterface(MainWindow *win, QObject *parent)
    : QObject(parent), m_win(win) {}

QString CctkInterface::cleanCmdForLog(const QString &rawCmd) const {
    return rawCmd;
}

// ---------------------------------------------------------------- helpers
QString CctkInterface::runRead(const QString &flag) const {
    const QString fullCmd = m_cmd + flag;
    m_win->appendLog(QStringLiteral("\n$ %1").arg(cleanCmdForLog(fullCmd)));

    QProcess p;
    p.start(QStringLiteral("/bin/sh"), {QStringLiteral("-c"), fullCmd});
    p.waitForFinished(-1);

    const QString out = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    const QString err = QString::fromUtf8(p.readAllStandardError()).trimmed();

    if (!out.isEmpty()) m_win->appendLog(out);
    if (!err.isEmpty()) m_win->appendLog(QStringLiteral("[stderr] %1").arg(err));
    if (out.isEmpty() && err.isEmpty()) m_win->appendLog(QStringLiteral("[no output]"));

    return out;
}

bool CctkInterface::runWrite(const QString &flagAndValue) {
    const QString fullCmd = m_cmd + flagAndValue;
    m_win->appendLog(QStringLiteral("\n$ %1").arg(cleanCmdForLog(fullCmd)));

    QProcess p;
    p.start(QStringLiteral("/bin/sh"), {QStringLiteral("-c"), fullCmd});
    p.waitForFinished(-1);

    const QString out = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    const QString err = QString::fromUtf8(p.readAllStandardError()).trimmed();

    if (!out.isEmpty()) m_win->appendLog(out);
    if (!err.isEmpty()) m_win->appendLog(QStringLiteral("[stderr] %1").arg(err));
    if (out.isEmpty() && err.isEmpty()) m_win->appendLog(QStringLiteral("[no output]"));

    return p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
}

// ------------------------------------------------------------------ read
void CctkInterface::readValues() {
    m_win->sendMsg(1, tr("Reading values..."));

    bool okThermal = false, okBat = false, okKbd = false;

    // -- ThermalManagement
    const QString resThermal = runRead(QStringLiteral("--ThermalManagement"));
    struct { const char *val; QRadioButton *rb; } thermalMap[] = {
        {"ThermalManagement=Optimized",        m_win->radioOptimized()},
        {"ThermalManagement=Cool",             m_win->radioCool()},
        {"ThermalManagement=Quiet",            m_win->radioQuiet()},
        {"ThermalManagement=UltraPerformance", m_win->radioUltra()},
    };
    for (auto &e : thermalMap) {
        if (resThermal == QLatin1String(e.val)) {
            e.rb->setChecked(true);
            m_lastThermal = e.rb;
            okThermal = true;
            break;
        }
    }

    // -- PrimaryBattChargeCfg
    const QString resBat = runRead(QStringLiteral("--PrimaryBattChargeCfg"));
    struct { const char *val; QRadioButton *rb; } batMap[] = {
        {"PrimaryBattChargeCfg=Adaptive",  m_win->radioAdaptive()},
        {"PrimaryBattChargeCfg=Standard",  m_win->radioStandard()},
        {"PrimaryBattChargeCfg=PrimAcUse", m_win->radioPrimAc()},
        {"PrimaryBattChargeCfg=Express",   m_win->expressCharge()},
    };
    for (auto &e : batMap) {
        if (resBat == QLatin1String(e.val)) {
            e.rb->setChecked(true);
            m_lastBattery = e.rb;
            okBat = true;
            break;
        }
    }
    if (!okBat && resBat.startsWith(QStringLiteral("PrimaryBattChargeCfg=Custom:"))) {
        const QString tail = resBat.section(QLatin1Char(':'), 1); // "start-stop"
        const QStringList parts = tail.split(QLatin1Char('-'));
        if (parts.size() == 2) {
            m_lastCustomStart = parts[0].toInt();
            m_lastCustomStop  = parts[1].toInt();
            m_win->entryStart()->setText(QString::number(m_lastCustomStart));
            m_win->entryStop()->setText(QString::number(m_lastCustomStop));
            m_win->radioCustom()->setChecked(true);
            m_lastBattery = m_win->radioCustom();
            m_win->entryStart()->setPlaceholderText(QString());
            m_win->entryStop()->setPlaceholderText(QString());
            okBat = true;
        }
    }

    // -- KbdBacklightTimeoutAc
    const QString resKbdAc = runRead(QStringLiteral("--KbdBacklightTimeoutAc"));
    {
        const QString v = resKbdAc.section(QLatin1Char('='), -1);
        static const QStringList opts = {
            "5s","10s","15s","30s","1m","5m","15m","Never"
        };
        const int idx = opts.indexOf(v);
        if (idx >= 0) {
            m_lastKbdAc = idx;
            m_win->dropdownKbdAc()->setCurrentIndex(idx);
            okKbd = true;
        }
    }

    // -- KbdBacklightTimeoutBatt
    const QString resKbdBat = runRead(QStringLiteral("--KbdBacklightTimeoutBatt"));
    {
        const QString v = resKbdBat.section(QLatin1Char('='), -1);
        static const QStringList opts = {
            "5s","10s","15s","30s","1m","5m","15m","Never"
        };
        const int idx = opts.indexOf(v);
        if (idx >= 0) {
            m_lastKbdBat = idx;
            m_win->dropdownKbdBat()->setCurrentIndex(idx);
            okKbd = true;
        }
    }

    // -- enable/disable
    if (okThermal || okBat || okKbd) {
        m_win->sendMsg(0, tr("Successfully read values"));
        if (!okThermal) m_win->setSensitive(
            false, {m_win->lblThermManag(), m_win->radioOptimized(),
                    m_win->radioCool(), m_win->radioQuiet(),
                    m_win->radioUltra()});
        if (!okBat) m_win->setSensitive(
            false, {m_win->lblBattChargeConf(), m_win->radioAdaptive(),
                    m_win->radioStandard(), m_win->radioPrimAc(),
                    m_win->expressCharge(), m_win->radioCustom(),
                    m_win->boxEntryThresholds()});
        if (!okKbd) m_win->setSensitive(
            false, {m_win->lblKbd(), m_win->lblKbdAc(),
                    m_win->lblKbdBat(), m_win->dropdownKbdAc(),
                    m_win->dropdownKbdBat()});
    } else {
        m_win->sendMsg(0,
            tr("Error fetching values. Check if DCC is installed and accessable"));
    }
}

// ------------------------------------------------------------------ write
void CctkInterface::setValues() {
    m_win->sendMsg(1, tr("Setting values..."));

    bool okThermal = false, okBat = false, okKbd = false, err = false;

    // -- ThermalManagement
    struct { QRadioButton *rb; const char *flag; } thermalMap[] = {
        {m_win->radioOptimized(), "ThermalManagement=Optimized"},
        {m_win->radioCool(),      "ThermalManagement=Cool"},
        {m_win->radioQuiet(),     "ThermalManagement=Quiet"},
        {m_win->radioUltra(),     "ThermalManagement=UltraPerformance"},
    };
    for (auto &e : thermalMap) {
        if (e.rb->isChecked() && e.rb != m_lastThermal) {
            m_lastThermal = e.rb;
            if (runWrite(QStringLiteral("--") + QLatin1String(e.flag)))
                okThermal = true;
            break;
        }
    }

    // -- PrimaryBattChargeCfg (non-custom)
    struct { QRadioButton *rb; const char *flag; } batMap[] = {
        {m_win->radioAdaptive(), "PrimaryBattChargeCfg=Adaptive"},
        {m_win->radioStandard(), "PrimaryBattChargeCfg=Standard"},
        {m_win->radioPrimAc(),   "PrimaryBattChargeCfg=PrimAcUse"},
        {m_win->expressCharge(), "PrimaryBattChargeCfg=Express"},
    };
    for (auto &e : batMap) {
        if (e.rb->isChecked() && e.rb != m_lastBattery) {
            m_lastBattery = e.rb;
            if (runWrite(QStringLiteral("--") + QLatin1String(e.flag)))
                okBat = true;
            break;
        }
    }

    // -- Custom thresholds
    if (m_win->radioCustom()->isChecked()) {
        try {
            const int startTres = qRound(m_win->entryStart()->text().toDouble());
            const int stopTres  = qRound(m_win->entryStop()->text().toDouble());

            // Guard against empty / non-numeric text (toDouble returns 0)
            const bool numeric =
                !m_win->entryStart()->text().trimmed().isEmpty() &&
                !m_win->entryStop()->text().trimmed().isEmpty() &&
                m_win->entryStart()->text().toDouble() != 0.0 &&
                m_win->entryStop()->text().toDouble() != 0.0;

            if (!numeric) throw std::runtime_error("parse");

            if (startTres >= stopTres) {
                err = true;
                m_win->sendMsg(0, tr("Error: Start treshold cannot be more than stop treshold"));
            } else if (stopTres - startTres < 5) {
                err = true;
                m_win->sendMsg(0, tr("Error: Difference between start en stop treshold should be 5 or more"));
            } else if (startTres < 50 || startTres > 95) {
                err = true;
                m_win->sendMsg(0, tr("Error: Start treshold cannot be less than 50 or more than 95"));
            } else if (stopTres < 55 || stopTres > 100) {
                err = true;
                m_win->sendMsg(0, tr("Error: Stop treshold cannot be less than 55 or more than 100"));
            } else if (m_lastCustomStart == startTres &&
                       m_lastCustomStop == stopTres &&
                       m_lastBattery == m_win->radioCustom()) {
                err = true;
                m_win->sendMsg(0, tr("Values not set. No changes detected"));
            } else {
                m_lastBattery    = m_win->radioCustom();
                m_lastCustomStart = startTres;
                m_lastCustomStop  = stopTres;
                const QString cmd = QStringLiteral(
                    "--PrimaryBattChargeCfg=Custom:%1-%2").arg(startTres).arg(stopTres);
                if (runWrite(cmd)) okBat = true;
            }
        } catch (const std::exception &) {
            err = true;
            m_win->sendMsg(0, tr("Error: Check custom treshold formatting"));
        }
    }

    // -- Kbd AC
    if (m_win->dropdownKbdAc()->currentIndex() != m_lastKbdAc) {
        static const char *opts[] = {"5s","10s","15s","30s","1m","5m","15m","Never"};
        const int idx = m_win->dropdownKbdAc()->currentIndex();
        m_lastKbdAc = idx;
        if (runWrite(QStringLiteral("--KbdBacklightTimeoutAc=") +
                     QLatin1String(opts[idx])))
            okKbd = true;
    }

    // -- Kbd Batt
    if (m_win->dropdownKbdBat()->currentIndex() != m_lastKbdBat) {
        static const char *opts[] = {"5s","10s","15s","30s","1m","5m","15m","Never"};
        const int idx = m_win->dropdownKbdBat()->currentIndex();
        m_lastKbdBat = idx;
        if (runWrite(QStringLiteral("--KbdBacklightTimeoutBatt=") +
                     QLatin1String(opts[idx])))
            okKbd = true;
    }

    if ((okThermal || okBat || okKbd) && !err)
        m_win->sendMsg(0, tr("Successfully applied changes"));
    else if (!err)
        m_win->sendMsg(0, tr("Values not set. No changes detected"));
}